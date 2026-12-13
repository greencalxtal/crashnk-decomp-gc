// REL unit .text 0x1CD450..0x1CD6F8 (from tu_1cd450).
//
// fn_1_1CD450(self): fn_1_1CE394(self); fn_1_1CDB88(self); release
//   self+0x68; self+0x68 = 0; self+0x24/+0x58/+0x5C = 0; do { if
//   (i>=0 && (u32)i<4) { release *(self+0x7C+i*4) if set; store 0; }
//   i++; } while (i<4); if (*(u8*)(self+0x8C)) for j<4:
//   fn_1_1BE7C0(self,j,0); release+clear self+0x30, self+0x34.
// fn_1_1CD5AC(self): list = self+0x3C; release items (count cached),
//   clear items (ctr loop, count reloaded), list+8 = 0; release+
//   clear self+0x28, self+0x2C; self+0x34 = 0; for i =
//   *(self+0x30+8)-1 down to 0: fn_80151084(self, i);
//   fn_1_1CE33C(self); self+0x20 = 0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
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
    s32 f20;          // 0x20
    char pad24[4];
    s32 f24;          // 0x24
    RefObj* f28;      // 0x28
    RefObj* f2C;      // 0x2C
    List* f30;        // 0x30 (list-like: +8 count read in CD5AC)
    RefObj* f34;      // 0x34
    char pad38[4];
    List* f3C;        // 0x3C
    char pad40[0x18];
    s32 f58;          // 0x58
    s32 f5C;          // 0x5C
    char pad60[8];
    RefObj* f68;      // 0x68
    char pad6C[0x10];
    RefObj* arr7C[4]; // 0x7C
    u8 f8C;           // 0x8C
};

extern "C" {
void fn_800590E4(void* p);
void fn_1_1CE394(void* self);
void fn_1_1CDB88(void* self);
void fn_1_1CE33C(void* self);
void fn_1_1BE7C0(void* a, s32 b, s32 c);
void fn_80151084(void* a, s32 b);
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

extern "C" void fn_1_1CD450(Self* self) {
    s32 i;
    s32 off;

    fn_1_1CE394(self);
    fn_1_1CDB88(self);
    refRelease(self->f68);
    self->f68 = 0;
    self->f24 = 0;
    self->f58 = 0;
    self->f5C = 0;
    i = 0;
    off = 0;
    do {
        if (i >= 0 && (u32)i < 4) {
            RefObj** slot = (RefObj**)((char*)self + off + 0x7C);
            refRelease(*slot);
            *slot = 0;
        }
        i++;
        off += 4;
    } while (i < 4);
    if (self->f8C != 0) {
        s32 j;
        for (j = 0; j < 4; j++) {
            fn_1_1BE7C0(self, j, 0);
        }
    }
    refRelease((RefObj*)self->f30);
    self->f30 = 0;
    refRelease(self->f34);
    self->f34 = 0;
}

extern "C" void fn_1_1CD5AC(Self* self) {
    s32 i;

    clearList(self->f3C);
    refRelease(self->f28);
    self->f28 = 0;
    refRelease(self->f2C);
    self->f2C = 0;
    self->f34 = 0;
    for (i = *(s32*)((char*)self->f30 + 8) - 1; i >= 0; i--) {
        fn_80151084(self, i);
    }
    fn_1_1CE33C(self);
    self->f20 = 0;
}
