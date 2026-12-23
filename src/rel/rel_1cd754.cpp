// REL unit .text 0x1CD754..0x1CD95C (from tu_1cd754).
//
// fn_1_1CD754(self): fn_1_1CDB88(self); self+0x28/+0x2C/+0x30 = 0.
// fn_1_1CD790(self): release+clear self+0x30, +0x34, +0x38 (each
//   store 0 unconditional); clear list at self+0x2C (release items,
//   zero items, count=0); clear list at self+0x28 (same);
//   fn_80151E38(self, 0); self+0xC = 0.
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
    char pad0[0xC];
    s32 f0C;         // 0x0C
    char pad10[0x18];
    List* f28;       // 0x28
    List* f2C;       // 0x2C
    RefObj* f30;     // 0x30
    RefObj* f34;     // 0x34
    RefObj* f38;     // 0x38
};

extern "C" {
void fn_800590E4(void* p);
void fn_1_1CDB88(void* self);
void fn_80151E38(void* a, s32 b);
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void clearList(List* list) {
    s32 i;
    s32 count = list->f8;

    for (i = 0; i < count; i++) {
        refRelease(list->items[i]);
    }
    count = list->f8;
    for (i = 0; i < count; i++) {
        list->items[i] = 0;
    }
    list->f8 = 0;
}

extern "C" void fn_1_1CD754(Self* self) {
    fn_1_1CDB88(self);
    self->f28 = 0;
    self->f2C = 0;
    self->f30 = 0;
}

extern "C" void fn_1_1CD790(Self* self) {
    refRelease(self->f30);
    self->f30 = 0;
    refRelease(self->f34);
    self->f34 = 0;
    refRelease(self->f38);
    self->f38 = 0;
    clearList(self->f2C);
    clearList(self->f28);
    fn_80151E38(self, 0);
    self->f0C = 0;
}
