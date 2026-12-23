// REL unit .text 0x1CD34C..0x1CD3D4 (from tu_1cd34c).
//
// fn_1_1CD34C(self): release self+0x3C if set; self+0x3C = 0;
//   fn_1_1CE440(self); fn_1_1CDB88(self); self+0x2C/+0x30/+0x34/+0x38
//   = -1; self+0x24/+0x28 = 0.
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

struct Self {
    char pad0[0x24];
    s32 f24;       // 0x24
    s32 f28;       // 0x28
    s32 f2C;       // 0x2C
    s32 f30;       // 0x30
    s32 f34;       // 0x34
    s32 f38;       // 0x38
    RefObj* f3C;   // 0x3C
};

extern "C" {
void fn_800590E4(void* p);
void fn_1_1CE440(void* self);
void fn_1_1CDB88(void* self);
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_1CD34C(Self* self) {
    refRelease(self->f3C);
    self->f3C = 0;
    fn_1_1CE440(self);
    fn_1_1CDB88(self);
    self->f2C = -1;
    self->f30 = -1;
    self->f34 = -1;
    self->f38 = -1;
    self->f24 = 0;
    self->f28 = 0;
}
