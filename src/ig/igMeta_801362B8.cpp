// Engine unit .text 0x801362B8..0x80136344: walk a list at +0x1C of the
// second argument and hand each element to fn_80136080 with the first
// argument (retail fn_801362B8, 1 function). Flags: cflags_engine in
// configure.py (GC/2.7).

struct Inner {
    char pad00[8];
    int count;      // +0x08
    char pad0C[4];
    void** items;   // +0x10
};

struct Outer {
    char pad00[0x1C];
    Inner* inner;   // +0x1C
};

extern "C" int fn_80136080(void* a, void* b);

extern "C" int fn_801362B8(void* a, Outer* b) {
    Inner* inner = b->inner;
    if (inner != 0) {
        void** p = inner->items;
        void** end = p + inner->count;
        while (p < end) {
            int r = fn_80136080(a, *p);
            if (r == 1) {
                return 0;
            }
            if (r == 2) {
                return 2;
            }
            p++;
        }
    }
    return 0;
}
