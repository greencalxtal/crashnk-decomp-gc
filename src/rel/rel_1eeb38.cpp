// REL unit .text 0x1EEB38..0x1EEBE4 (fn_1_1EEB38): release every
// element of the list at arg0+8, zero the array and clear its count.
// Verified against the retail disassembly.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

struct List {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
};

struct Self {
    u8 pad00[8];
    List* f8;         // +0x08
};

extern "C" void fn_800590E4(void* p);

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

extern "C" void fn_1_1EEB38(Self* arg0) {
    List* list = arg0->f8;
    s32 n = list->count;
    for (int i = 0; i < n; i++)
        releaseRef((Rt*)list->items[i]);
    for (int i = 0; i < list->count; i++)
        list->items[i] = 0;
    list->count = 0;
}
