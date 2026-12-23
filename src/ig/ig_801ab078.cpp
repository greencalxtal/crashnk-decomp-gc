// DOL .text 0x801AB078..0x801AB38C: scratch buffer users count and record
// lookup (fn_801AB078, fn_801AB0C0, fn_801AB114, fn_801AB328).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

extern "C" {
void* memset(void* p, int v, unsigned long n);
int strncmp(const char* a, const char* b, unsigned long n);
extern int lbl_80275518;
extern char lbl_8027551C[];
extern int lbl_8022D520[];
}

struct Buf {
    char* base;
    int len;
};

struct Span {
    char* ptr;
    int n;
};

extern "C" void fn_801AB078(void) {
    if (--lbl_80275518 == 0)
        memset(lbl_8027551C, 0, 0xC00);
}

extern "C" void fn_801AB0C0(void) {
    if (lbl_80275518 == 0)
        memset(lbl_8027551C, 0, 0xC00);
    lbl_80275518++;
}

/* A record is a 7-byte name, then 7 signed index bytes at +8 that fold into
 * the size of the payload, then the payload behind a 0x10-byte header. */
static int rec_size(const char* rec) {
    unsigned g = 0;
    for (int k = 0; k < 7; k++)
        g = (g << 4) + (unsigned)lbl_8022D520[(signed char)rec[8 + k]];
    return (int)g;
}

extern "C" char* fn_801AB114(const Buf* in, const char* name, const char* name2, Span* out) {
    out->ptr = 0;
    out->n = 0;
    char* cur = in->base;
    char* end = in->base + in->len;
    while (cur < end) {
        if (strncmp(cur, name, 7) == 0) {
            out->ptr = cur + 0x10;
            out->n = rec_size(cur);
            return cur;
        }
        if (name2 && strncmp(cur, name2, 7) == 0)
            return 0;
        cur += rec_size(cur) + 0x10;
    }
    return 0;
}

/* Splits a window of `limit` bytes off the span src into a and leaves the
 * remainder in b (b->ptr is null when nothing is left). */
extern "C" void fn_801AB328(const Span* src, int limit, Span* a, Span* b) {
    a->ptr = src->ptr;
    a->n = src->n;
    b->n = a->n;
    if (a->n > limit)
        a->n = limit;
    b->n -= a->n;
    if (b->n != 0)
        b->ptr = a->ptr + a->n;
    else
        b->ptr = 0;
}
