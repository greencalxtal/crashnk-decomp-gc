// REL unit .text 0x1CDC18..0x1CDCC8 (from tu_1cdc18).
//
// fn_1_1CDC18(self): self+0x2C = 0; list = self+0x28; count =
//   list+0x8 (cached); for i<count: release list->items[i]
//   (items at list+0x10, reloaded each iteration); then for
//   j<list+0x8 (reloaded): items[j] = 0; list+0x8 = 0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct List {
    char pad0[8];
    s32 f8;          // 0x08
    char padC[4];
    RefObj** items;  // 0x10
};

struct Self {
    char pad0[0x28];
    List* f28;  // 0x28
    s32 f2C;    // 0x2C
};

extern "C" {
void fn_800590E4(void* p);
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_1CDC18(Self* self) {
    List* list;
    s32 i;
    s32 count;

    self->f2C = 0;
    list = self->f28;
    count = list->f8;
    for (i = 0; i < count; i++) {
        refRelease(list->items[i]);
    }
    count = list->f8;
    for (i = 0; i < count; i++) {
        list->items[i] = 0;
    }
    list->f8 = 0;
}
