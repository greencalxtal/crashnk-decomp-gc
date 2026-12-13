// REL unit .text 0x1D0AB8..0x1D0BC8 (from tu_1d0ab8).
//
// fn_1_1D0AB8(void): fn_80006FAC(&lbl_1_bss_51154, &fn_1_1D0170, 0xC, 8).
// fn_1_1D0AF0(self): *(self+0)=*(self+4)=*(self+8)=0 (words).
// fn_1_1D0B04(self, arg): if self: if (self+4)!=0 and *(self+4):
//   release *(self+4); if ((s16)arg > 0) fn_80006E00(self); return self.
//   (The self+4 test is the embedded-ref destructor guard in retail:
//   addic. on self+4. arg is sign-extended (extsh) before compare.)
// fn_1_1D0B80(self): fn_80007024(self+0x4, &fn_1_1D0BC8, 0, 0x24, 4);
//   return self.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;
typedef short s16;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Self {
    u32 f0;        // 0x00
    RefObj* f4;    // 0x04
    u32 f8;        // 0x08
};

extern "C" {
extern char lbl_1_bss_51154[];
void fn_1_1D0170(void);
void fn_1_1D0BC8(void);
void fn_80006FAC(void* a, void* b, s32 c, s32 d);
void fn_80006E00(void* a);
void fn_80007024(void* a, void* b, void* c, s32 d, s32 e);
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

extern "C" void fn_1_1D0AB8(void) {
    fn_80006FAC(lbl_1_bss_51154, (void*)&fn_1_1D0170, 0xC, 8);
}

extern "C" void fn_1_1D0AF0(Self* self) {
    self->f0 = 0;
    self->f4 = 0;
    self->f8 = 0;
}

extern "C" Self* fn_1_1D0B04(Self* self, s16 arg) {
    if (self != 0) {
        if ((char*)self + 4 != 0) {
            refRelease(self->f4);
        }
        if (arg > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" Self* fn_1_1D0B80(Self* self) {
    fn_80007024((char*)self + 4, (void*)&fn_1_1D0BC8, 0, 0x24, 4);
    return self;
}
