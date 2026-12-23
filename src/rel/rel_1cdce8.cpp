// REL unit .text 0x1CDCE8..0x1CDD9C (from tu_1cdce8).
//
// fn_1_1CDCE8(self): fn_1_1C4D7C(self); list = self+0x20; count =
//   list+0x8 (cached); for i<count: release list->items[i]; then for
//   j<list+0x8 (reloaded, ctr loop): items[j] = 0; list+0x8 = 0.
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
    char pad0[0x20];
    List* f20;  // 0x20
};

extern "C" {
void fn_800590E4(void* p);
void fn_1_1C4D7C(void* self);
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_1CDCE8(Self* self) {
    List* list;
    s32 i;
    s32 count;

    fn_1_1C4D7C(self);
    list = self->f20;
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
