// REL unit .text 0xD5344..0xD546C (weapons: effect holder ctor/dtor, carved
// from auto/tu_0d5344; the three functions after 0xD546C stay in the auto unit).
//
// fn_1_D5344 stores the owner, initialises the +0x4 sub-object through
// fn_1_AE7C0, installs the lbl_1_data_121A4 vtable pair (+0xC and +0x4 =
// +0xC-8), clears the +0x14/+0x15 bytes and allocates an 8-byte entry from the
// owner's vtable slot 0x1C: {owner, 0} stored at +0x10.
// fn_1_D53D8 is the destructor: same vtable pair, fn_1_13AE44 on the +0x10
// entry, its vtable 0x2C release from the entry's first word, fn_1_AE80C on
// +0x4 and the conditional delete.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d5344.s).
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

struct SelfD5 {
    void* f0;      // 0x00
    Vtbl* f4;      // 0x04
    u32 f8;        // 0x08
    Vtbl* fC;      // 0x0C
    void* f10;     // 0x10
    u8 b14;        // 0x14
    u8 b15;        // 0x15
};

extern "C" {
extern char lbl_1_data_121A4[];

void fn_1_AE7C0(void* p, void* a);
void fn_1_AE80C(void* p, s32 a);
void fn_1_13AE44(void* p);
void fn_80006E00(void* self);

void* fn_1_D5344(SelfD5* self, void* owner) {
    self->f0 = owner;
    fn_1_AE7C0(&self->f4, owner);
    self->fC = (Vtbl*)lbl_1_data_121A4;
    self->f4 = (Vtbl*)(lbl_1_data_121A4 + 8);
    self->b14 = 0;
    self->b15 = 0;
    void* entry = (*(Vtbl**)owner)->fn1C(owner, 8);
    if (entry != 0) {
        *(void**)entry = owner;
        *(void**)((char*)entry + 4) = 0;
    }
    self->f10 = entry;
    return self;
}

void* fn_1_D53D8(SelfD5* self, s16 count) {
    if (self != 0) {
        self->fC = (Vtbl*)lbl_1_data_121A4;
        self->f4 = (Vtbl*)(lbl_1_data_121A4 + 8);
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
