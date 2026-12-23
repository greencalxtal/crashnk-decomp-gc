// REL unit .text 0x1CDFDC..0x1CE094 (from tu_1cdfdc).
//
// fn_1_1CDFDC(self): fn_1_1C483C(self, 0) (r3=self pass-through, r4=0);
//   list = self+0x28; count = list+0x8 (cached); for i<count: release
//   list->items[i]; then for j<list+0x8 (reloaded, ctr loop):
//   items[j] = 0; list+0x8 = 0.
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
};

extern "C" {
void fn_800590E4(void* p);
void fn_1_1C483C(void* a, s32 b);
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_1CDFDC(Self* self) {
    List* list;
    s32 i;
    s32 count;

    fn_1_1C483C(self, 0);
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
