/* Heap overflow finder, for when glibc only says "corrupted top size": 16 guard
 * bytes per block, recent blocks rechecked on every malloc/free.
 *   arm-linux-gnueabihf-gcc -shared -fPIC -O1 -o build/heapcheck.so port/tools/heapcheck.c -ldl
 *   PRE=$PWD/build/heapcheck.so port/tools/run_arm.sh
 * MC_SIZE=<n> also records the code addresses on the stack of n-byte allocations
 * ("MC st"), to feed addr2line when the caller is only the arena allocator. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <execinfo.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
extern void* __libc_malloc(size_t); extern void __libc_free(void*);
#define G 16
#define N (1<<18)
#define R 256
static struct B { unsigned char* p; size_t n; void* bt[10]; int d; void* ra; unsigned st[24]; } tab[N], *rec[R];
static unsigned ri; static int done; static size_t watch; static __thread int in;
static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;
static unsigned h(void* p) { return ((unsigned long)p >> 3) * 2654435761u % N; }
static int chk(struct B* b, const char* at) {
    if (done || !b->p || b->p == (void*)1) return 0;
    for (int k = 0; k < G; k++) if (b->p[b->n + k] != 0xA5) {
        done = 1; dprintf(2, "MC overflow size=%zu off=%d val=%02x seen_at=%s\n", b->n, k, b->p[b->n+k], at);
        { Dl_info i; dladdr(b->ra, &i); dprintf(2, "MC ra=%p %s base=%p\n", b->ra, i.dli_fname ? i.dli_fname : "?", i.dli_fbase); }
        for (int j = 0; j < 24; j++) dprintf(2, "MC st %x\n", b->st[j]);
        dprintf(2, "MC data="); for (size_t j = 0; j < b->n + 4; j++) { unsigned char c = b->p[j]; if (c >= 32 && c < 127) dprintf(2, "%c", c); else dprintf(2, "<%02x>", c); } dprintf(2, "\n"); dprintf(2, "MC seen from:\n");
        void* bt[12]; int d = backtrace(bt, 12); backtrace_symbols_fd(bt, d, 2); return 1; }
    return 0;
}
static __thread void* g_ra;
static void add(void* p, size_t n) {
    memset((char*)p + n, 0xA5, G);
    for (unsigned i = h(p);; i = (i + 1) % N) if (!tab[i].p || tab[i].p == (void*)1) {
        tab[i].p = p; tab[i].n = n; tab[i].ra = g_ra; memset(tab[i].st, 0, sizeof tab[i].st);
        if (n == watch) { unsigned* sp = (unsigned*)__builtin_frame_address(0); int c = 0;
            for (int k = 0; k < 600 && c < 24; k++) if ((sp[k] & 1) && sp[k] > 0x20000 && sp[k] < 0x480000) tab[i].st[c++] = sp[k]; } rec[ri++ % R] = &tab[i]; return; }
}
static void recent(const char* at) { for (int i = 0; i < R; i++) if (rec[i] && chk(rec[i], at)) return; }
static void* alloc(size_t n) {
    void* p = __libc_malloc(n + G);
    if (in || !p) return p;
    in = 1; pthread_mutex_lock(&mu); recent("alloc"); add(p, n); pthread_mutex_unlock(&mu); in = 0; return p;
}
static struct B* find(void* p) { for (unsigned i = h(p), k = 0; k < N && tab[i].p; k++, i = (i + 1) % N) if (tab[i].p == p) return &tab[i]; return 0; }
void* malloc(size_t n) { g_ra = __builtin_return_address(0); return alloc(n); }
void free(void* p) {
    if (p && !in) { in = 1; pthread_mutex_lock(&mu); struct B* b = find(p); if (b) { chk(b, "free"); b->p = (void*)1; } recent("free"); pthread_mutex_unlock(&mu); in = 0; }
    __libc_free(p);
}
void* calloc(size_t a, size_t b) { g_ra = __builtin_return_address(0); void* p = alloc(a * b); if (p) memset(p, 0, a * b); return p; }
void* realloc(void* p, size_t n) {
    if (!p) return alloc(n);
    in++; pthread_mutex_lock(&mu); struct B* b = find(p); size_t o = b ? b->n : n; if (b) chk(b, "realloc"); pthread_mutex_unlock(&mu); in--;
    void* q = alloc(n); if (q) memcpy(q, p, o < n ? o : n); free(p); return q;
}
__attribute__((constructor)) static void init(void) { const char* e = getenv("MC_SIZE"); watch = e ? strtoul(e, 0, 0) : (size_t)-1; }
__attribute__((destructor)) static void end(void) { for (int i = 0; i < N; i++) if (chk(&tab[i], "exit")) return; dprintf(2, "MC exit clean\n"); }
