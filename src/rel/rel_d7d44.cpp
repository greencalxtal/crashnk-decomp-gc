// REL unit .text 0xD7D44..0xD7E7C (weapons: effect holder ctor/dtor, carved
// from auto/tu_0d7d44; the rest stays in the auto unit).
//
// fn_1_D7D44 is the -4 this-adjusting thunk into fn_1_D78AC.
// fn_1_D7D4C stores the owner, initialises +0x4 through fn_1_AE7C0, installs
// the lbl_1_data_121C0 vtable pair (+0xC and +0x4 = +0xC-8), clears
// +0x14/+0x18/+0x1C/+0x20 and puts an 8-byte {owner, 0} entry from the
// owner's vtable 0x1C at +0x10. fn_1_D7DE8 is the destructor: same vtable
// pair, fn_1_13AE44 on the entry, its first word's vtable 0x2C release,
// fn_1_AE80C(+0x4, 0) and the conditional delete.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d7d44.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

struct Vtbl {
    u8 pad0[0x1C];
    void* (*fn1C)(void* self, u32 size);  // 0x1C
    u8 pad20[0xC];
    void (*fn2C)(void* self, void* arg);  // 0x2C
};

struct SelfD7 {
    void* f0;      // 0x00
    Vtbl* f4;      // 0x04
    u32 f8;        // 0x08
    Vtbl* fC;      // 0x0C
    void* f10;     // 0x10
    u8 b14;        // 0x14
    u8 pad15[3];
    u32 f18;       // 0x18
    u32 f1C;       // 0x1C
    u32 f20;       // 0x20
};

extern "C" {
extern char lbl_1_data_121C0[];

void fn_1_D78AC(void* self);
void fn_1_AE7C0(void* p, void* a);
void fn_1_AE80C(void* p, s32 a);
void fn_1_13AE44(void* p);
void fn_80006E00(void* self);

void fn_1_D7D44(void* self) {
    fn_1_D78AC((char*)self - 4);
}

void* fn_1_D7D4C(SelfD7* self, void* owner) {
    self->f0 = owner;
    fn_1_AE7C0(&self->f4, owner);
    self->fC = (Vtbl*)lbl_1_data_121C0;
    self->f4 = (Vtbl*)(lbl_1_data_121C0 + 8);
    self->b14 = 0;
    self->f18 = 0;
    self->f1C = 0;
    self->f20 = 0;
    void* entry = (*(Vtbl**)owner)->fn1C(owner, 8);
    if (entry != 0) {
        *(void**)entry = owner;
        *(void**)((char*)entry + 4) = 0;
    }
    self->f10 = entry;
    return self;
}

void* fn_1_D7DE8(SelfD7* self, s16 count) {
    if (self != 0) {
        self->fC = (Vtbl*)lbl_1_data_121C0;
        self->f4 = (Vtbl*)(lbl_1_data_121C0 + 8);
        void* entry = self->f10;
        fn_1_13AE44(entry);
        void* owner = *(void**)entry;
        (*(Vtbl**)owner)->fn2C(owner, entry);
        fn_1_AE80C(&self->f4, 0);
        if (count > 0)
            fn_80006E00(self);
    }
    return self;
}
}
