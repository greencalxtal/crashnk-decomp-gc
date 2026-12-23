// REL unit .text 0x1CE09C..0x1CE33C (from tu_1ce09c).
//
// fn_1_1CE09C(self): self+0x08 = -1; self+0x0C = 0.
// fn_1_1CE0B0(self): release self+0x0C if set; self+0x0C = 0.
// fn_1_1CE108(arg0): fn_1_1C4D7C(arg0); for i = fn_80136720(arg0)-1
//   down to 0: entry = fn_8013672C(arg0, i); slot8C from *arg0's
//   vtable with (&sp8, arg0, *(entry+8)); release *(entry+8) if set;
//   *(entry+8) = 0. (sp8 is written by the slot call and never read.)
// fn_1_1CE1B4(self): fn_1_1CE394(self); fn_80148528(self);
//   fn_801483D8(self,0); fn_80148448(self,0); fn_80148368(self,0);
//   self+0x08 = 0; release self+0x68; self+0x68 = 0; self+0x24 =
//   self+0x58 = self+0x5C = 0; do { if (i>=0 && (u32)i<4) { release
//   *(self+0x7C+i*4) if set; *(self+0x7C+i*4) = 0; } i++; } while
//   (i<4); if (*(u8*)(self+0x8C)) for j<4: fn_1_1BE7C0(self,j,0);
//   release+clear self+0x30, self+0x34.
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

struct Self {
    char pad0[8];
    s32 f08;          // 0x08
    RefObj* f0C;      // 0x0C
    char pad10[0x14];
    s32 f24;          // 0x24
    char pad28[8];
    RefObj* f30;      // 0x30
    RefObj* f34;      // 0x34
    char pad38[0x20];
    s32 f58;          // 0x58
    s32 f5C;          // 0x5C
    char pad60[8];
    RefObj* f68;      // 0x68
    char pad6C[0x10];
    RefObj* arr7C[4]; // 0x7C
    u8 f8C;           // 0x8C
};

struct Entry {
    char pad0[8];
    RefObj* f8;  // 0x08
};

extern "C" {
void fn_800590E4(void* p);
void fn_1_1C4D7C(void* self);
void fn_1_1CE394(void* self);
void fn_1_1BE7C0(void* a, s32 b, s32 c);
s32 fn_80136720(void* a);
void* fn_8013672C(void* a, s32 b);
void fn_80148528(void* a);
void fn_801483D8(void* a, s32 b);
void fn_80148448(void* a, s32 b);
void fn_80148368(void* a, s32 b);
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_1CE09C(Self* self) {
    self->f08 = -1;
    self->f0C = 0;
}

extern "C" void fn_1_1CE0B0(Self* self) {
    refRelease(self->f0C);
    self->f0C = 0;
}

extern "C" void fn_1_1CE108(void* arg0) {
    void* sp8;
    s32 i;

    fn_1_1C4D7C(arg0);
    for (i = fn_80136720(arg0) - 1; i >= 0; i--) {
        Entry* entry = (Entry*)fn_8013672C(arg0, i);
        void** vt = *(void***)arg0;
        ((void (*)(void*, void*, void*))vt[0x8C / 4])(&sp8, arg0, entry->f8);
        refRelease(entry->f8);
        entry->f8 = 0;
    }
}

extern "C" void fn_1_1CE1B4(Self* self) {
    s32 i;
    s32 off;

    fn_1_1CE394(self);
    fn_80148528(self);
    fn_801483D8(self, 0);
    fn_80148448(self, 0);
    fn_80148368(self, 0);
    self->f08 = 0;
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
    refRelease(self->f30);
    self->f30 = 0;
    refRelease(self->f34);
    self->f34 = 0;
}
