// Differential test of the arena allocator (0x80010760..0x800194D0). The same
// harness is linked once against the retail objects and once against ours;
// each run drives a random operation sequence on a heap at a fixed address and
// prints one line per operation. run.py compares the two traces.
//
// Everything the arena needs from the rest of the engine is stubbed here.

#include "ig/ig_arena.h"

typedef unsigned long u32;

extern "C" {
int sys_write(int fd, const void* data, u32 size);
void sys_exit(int code);
void* sys_mmap(u32 address, u32 size);

void fn_80010760(igArenaMemoryPool* pool);
void fn_80012C60(igArenaMemoryPool* pool, u32 address, int size);
void fn_80012F18(int* out, igArenaMemoryPool* pool);
int fn_80014830(igArenaMemoryPool* pool);
void* fn_80014F24(igArenaMemoryPool* pool, u32 size);
void fn_80016540(igArenaMemoryPool* pool, void* memory);
void* fn_80017570(igArenaMemoryPool* pool, void* memory, u32 size);
void* fn_80018974(igArenaMemoryPool* pool, u32 alignment, u32 size);
}

/* ---- globals the arena refers to ------------------------------------- */

extern "C" {
char lbl_801EEB98[0x1200];   /* assert strings: only their offsets matter */
unsigned char lbl_80232898[0x100]; /* "ignore this assert" bytes */
static unsigned char s_context[4];
igContext* lbl_802329D0 = (igContext*)s_context;
igResult lbl_802339D8; /* success, set in main */
igResult lbl_802339DC; /* failure, set in main */
}

/* ---- output ---------------------------------------------------------- */

static char s_line[256];
static int s_length;

static void put(const char* text) {
    while (*text && s_length < 250)
        s_line[s_length++] = *text++;
}

static void putHex(u32 value) {
    char digits[9];
    for (int i = 0; i < 8; i++)
        digits[i] = "0123456789abcdef"[(value >> (28 - i * 4)) & 15];
    digits[8] = 0;
    put(digits);
}

static void putField(const char* name, u32 value) {
    put(" ");
    put(name);
    put("=");
    putHex(value);
}

static void endLine() {
    s_line[s_length++] = '\n';
    sys_write(1, s_line, s_length);
    s_length = 0;
}

/* ---- libc ------------------------------------------------------------ */

extern "C" void* memcpy(void* to, const void* from, u32 size) {
    unsigned char* d = (unsigned char*)to;
    const unsigned char* s = (const unsigned char*)from;
    while (size--)
        *d++ = *s++;
    return to;
}

extern "C" void* memmove(void* to, const void* from, u32 size) {
    unsigned char* d = (unsigned char*)to;
    const unsigned char* s = (const unsigned char*)from;
    if (d < s) {
        while (size--)
            *d++ = *s++;
    } else {
        d += size;
        s += size;
        while (size--)
            *--d = *--s;
    }
    return to;
}

/* ---- the system under the arena -------------------------------------- */

#define FIXED_BASE 0x20000000
#define STATE_ADDRESS (FIXED_BASE + 0x0000)
#define POOL_ADDRESS (FIXED_BASE + 0x1000)
#define RANGES_ADDRESS (FIXED_BASE + 0x2000)
#define FIXED_SIZE 0x10000
#define HEAP_BASE 0x30000000
#define HEAP_SIZE 0x04000000
#define PAGE 0x1000

static u32 s_brk = HEAP_BASE;
static u32 s_high = HEAP_BASE;
static int s_gapEvery; /* nonzero: some in-place growths are refused */
static int s_growCount;
static u32 s_reports;
static u32 s_reportHash;
static u32 s_outOfMemory;

static u32 mix(u32 hash, u32 value) { return (hash ^ value) * 16777619u; }

extern "C" int fn_800643C8(const char* format, ...) {
    s_reports++;
    s_reportHash = mix(s_reportHash, (u32)(format - lbl_801EEB98));
    return 1;
}

extern "C" void fn_8006F920() {}
extern "C" u32 fn_8004E494(igArenaMemoryPool* pool) { return pool->_64; }
extern "C" void fn_8005256C(int arg, igArenaMemoryPool* pool) {}
extern "C" void fn_80019BE4(igArenaMemoryPool* pool) {}
extern "C" void fn_80019C24(igArenaMemoryPool* pool) {}

/* pool vtable */
static igU8 vOutOfMemory(igArenaMemoryPool* pool, u32 size, int kind) {
    s_outOfMemory++;
    return 0;
}
static u32 vRawMemory(igArenaMemoryPool* pool) { return HEAP_BASE; }
static igU8 vReclaim(igArenaMemoryPool* pool) { return 0; }
static void vValidate(int* out, igArenaMemoryPool* pool) { *out = 0; }

static u32 vGrow(igArenaMemoryPool* pool, u32 end, u32 size) {
    if (pool->_50 != 0 || size > HEAP_BASE + HEAP_SIZE - s_brk - 2 * PAGE)
        return 0xFFFFFFFF;
    if (end != 0) {
        if (end != s_brk)
            return 0xFFFFFFFF;
        if (s_gapEvery && ++s_growCount % s_gapEvery == 0)
            return 0xFFFFFFFF;
    } else {
        if (s_gapEvery)
            s_brk += PAGE; /* a separate block */
        end = s_brk;
    }
    s_brk = end + size;
    if (s_brk > s_high)
        s_high = s_brk;
    pool->_30 += size;
    return end;
}

static void vRelease(int* out, igArenaMemoryPool* pool, u32 address, int size) {
    if (address + size == s_brk) {
        s_brk = address;
        pool->_30 -= size;
    }
    *out = 0;
}

static u32 vLow(igArenaMemoryPool* pool) { return HEAP_BASE; }
static u32 vHigh(igArenaMemoryPool* pool) { return pool->_50 ? HEAP_BASE + (u32)pool->_50 + 16 : s_high; }
static void vUpdateRange(igArenaMemoryPool* pool, u32 address, int size) {
    fn_80012C60(pool, address, size);
}

/* system allocator object: +0x18 reallocate, +0x38 page size, +0x48 info */
static void* sReallocate(void* self, void* memory, u32 size) {
    return size <= FIXED_SIZE - 0x2000 ? (void*)RANGES_ADDRESS : 0;
}
static u32 sPageSize(void* self) { return PAGE; }
static void sInfo(void* self, void* out) {}

static void* s_poolVtable[0x180 / 4];
static void* s_systemVtable[0x50 / 4];
static void** s_system = s_systemVtable;
extern "C" {
void* lbl_80233B78 = &s_system;
}

/* ---- the random program ---------------------------------------------- */

static u32 s_seed;
static u32 random(u32 limit) {
    s_seed ^= s_seed << 13;
    s_seed ^= s_seed >> 17;
    s_seed ^= s_seed << 5;
    return s_seed % limit;
}

#define SLOTS 96
static unsigned char* s_memory[SLOTS];
static u32 s_size[SLOTS];
static u32 s_damaged;

static u32 randomSize(int huge) {
    u32 kind = random(100);
    if (kind < 40)
        return random(72);
    if (kind < 70)
        return random(0x300);
    if (kind < 90)
        return random(0x3000);
    if (kind < 99 || !huge)
        return random(0x30000);
    return 0xFFF00 + random(0x40000); /* needs a long chunk header */
}

/* The first and last bytes of every block carry its slot number. */
static void fill(int slot) {
    for (u32 i = 0; i < s_size[slot]; i++) {
        if (i == 32 && s_size[slot] > 64)
            i = s_size[slot] - 32;
        s_memory[slot][i] = (unsigned char)(slot + i);
    }
}

static void verify(int slot, u32 size) {
    for (u32 i = 0; i < size; i++) {
        if (i == 32 && s_size[slot] > 64)
            i = s_size[slot] - 32;
        if (i < size && s_memory[slot][i] != (unsigned char)(slot + i)) {
            s_damaged++;
            return;
        }
    }
}

static u32 hashWords(u32 hash, u32 from, u32 to) {
    for (const u32* p = (const u32*)from; p < (const u32*)to; p++)
        hash = mix(hash, *p);
    return hash;
}

static u32 parse(const char* text) {
    u32 value = 0;
    while (*text)
        value = value * 10 + (*text++ - '0');
    return value;
}

/* arguments: seed ops tag check report flags fixed reserve gap huge hashEvery */
extern "C" int main(int argc, char** argv) {
    if (argc != 12)
        return 2;
    s_seed = parse(argv[1]) * 2654435761u + 1;
    u32 operations = parse(argv[2]);
    s_gapEvery = parse(argv[9]);
    int huge = parse(argv[10]);
    u32 hashEvery = parse(argv[11]);

    if (sys_mmap(FIXED_BASE, FIXED_SIZE) != (void*)FIXED_BASE ||
        sys_mmap(HEAP_BASE, HEAP_SIZE) != (void*)HEAP_BASE)
        return 3;

    lbl_802339D8.value = 0;
    lbl_802339DC.value = 1;

    s_poolVtable[0x50 / 4] = (void*)vOutOfMemory;
    s_poolVtable[0x5C / 4] = (void*)vRawMemory;
    s_poolVtable[0x64 / 4] = (void*)vReclaim;
    s_poolVtable[0x15C / 4] = (void*)vValidate;
    s_poolVtable[0x164 / 4] = (void*)vGrow;
    s_poolVtable[0x168 / 4] = (void*)vRelease;
    s_poolVtable[0x174 / 4] = (void*)vLow;
    s_poolVtable[0x178 / 4] = (void*)vHigh;
    s_poolVtable[0x17C / 4] = (void*)vUpdateRange;
    s_systemVtable[0x18 / 4] = (void*)sReallocate;
    s_systemVtable[0x38 / 4] = (void*)sPageSize;
    s_systemVtable[0x48 / 4] = (void*)sInfo;

    igArenaMemoryPool* pool = (igArenaMemoryPool*)POOL_ADDRESS;
    *(void***)pool = s_poolVtable;
    pool->_08 = (igArenaState*)STATE_ADDRESS;
    pool->_64 = parse(argv[3]);
    pool->_68 = parse(argv[4]);
    pool->_6C = parse(argv[5]);
    pool->_70 = parse(argv[6]);
    pool->_50 = parse(argv[7]);
    pool->_58 = parse(argv[8]);

    /* A pool that skips the bins goes straight to the top chunk, so malloc
     * never gets to set the arena up by itself. */
    if (pool->_70 & 0x10)
        fn_80010760(pool);

    for (u32 n = 0; n < operations; n++) {
        int slot = random(SLOTS);
        u32 choice = random(100);
        const char* name;
        u32 argument = 0;
        void* result = 0;

        put("#");
        putHex(n);
        if (choice < 2) {
            name = " trim ";
            put(name);
            endLine();
            result = (void*)fn_80014830(pool);
        } else if (choice < 3 && pool->_68 >= 1) {
            name = " check ";
            put(name);
            endLine();
            int status;
            fn_80012F18(&status, pool);
            result = (void*)status;
        } else if (!s_memory[slot]) {
            argument = randomSize(huge);
            if (choice < 20) {
                u32 alignment = 1 << (3 + random(10));
                put(" memalign ");
                putField("align", alignment);
                putField("size", argument);
                endLine();
                result = fn_80018974(pool, alignment, argument);
            } else {
                put(" malloc ");
                putField("size", argument);
                endLine();
                result = fn_80014F24(pool, argument);
            }
            if (result) {
                s_memory[slot] = (unsigned char*)result;
                s_size[slot] = argument;
                fill(slot);
            }
        } else if (choice < 35) {
            argument = randomSize(huge);
            put(" realloc ");
            putField("ptr", (u32)s_memory[slot]);
            putField("old", s_size[slot]);
            putField("size", argument);
            endLine();
            verify(slot, s_size[slot]);
            result = fn_80017570(pool, s_memory[slot], argument);
            if (result) {
                u32 kept = argument < s_size[slot] ? argument : s_size[slot];
                s_memory[slot] = (unsigned char*)result;
                /* only the head is certain to be where fill() put it */
                if (kept > 32)
                    kept = 32;
                verify(slot, kept);
                s_size[slot] = argument;
                fill(slot);
            }
        } else {
            put(" free ");
            putField("ptr", (u32)s_memory[slot]);
            putField("size", s_size[slot]);
            endLine();
            verify(slot, s_size[slot]);
            fn_80016540(pool, s_memory[slot]);
            s_memory[slot] = 0;
        }

        put("=");
        putField("result", (u32)result);
        putField("brk", s_brk);
        putField("reports", s_reports);
        putField("which", s_reportHash);
        putField("oom", s_outOfMemory);
        putField("damaged", s_damaged);
        if (n % hashEvery == 0 || n + 1 == operations) {
            putField("state", hashWords(2166136261u, STATE_ADDRESS, STATE_ADDRESS + 0x814));
            putField("pool", hashWords(2166136261u, POOL_ADDRESS + 4, POOL_ADDRESS + 0x90));
            putField("ranges", hashWords(2166136261u, RANGES_ADDRESS, RANGES_ADDRESS + 0x400));
            putField("heap", hashWords(2166136261u, HEAP_BASE, s_high));
        }
        endLine();
    }
    put("done");
    endLine();
    return 0;
}
