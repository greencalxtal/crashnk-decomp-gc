// REL unit .text 0x165BE0..0x165BF4: returns whether the word at
// self+0xC differs from -1.
// Names are placeholders: only the offset is verified from the retail
// code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rel165BE0Obj {
    u8 pad0[0xC];
    u32 fC;      // 0x0C
};

extern "C" s32 fn_1_165BE0(Rel165BE0Obj* self) {
    return (s32)(self->fC != 0xFFFFFFFFu);
}
