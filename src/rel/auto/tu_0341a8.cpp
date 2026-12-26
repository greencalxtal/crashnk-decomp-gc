// REL unit .text 0x341A8..0x341E4 (fn_1_341A8: init of a 0x10-byte record).
// Retail writes the first data pointer and then overwrites it with the last
// one, so the dead stores are kept to keep the store order of the asm.

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;

extern "C" {
extern u8 lbl_1_data_35B8[];
extern u8 lbl_1_data_35C8[];
extern u8 lbl_1_data_3984[];
}

extern "C" void* fn_1_341A8(void* self, s32 arg) {
    u8* p = (u8*)self;
    *(s32*)(p + 0x0) = arg;
    *(void**)(p + 0x4) = lbl_1_data_35B8;
    *(void**)(p + 0x4) = lbl_1_data_35C8;
    *(u8*)(p + 0x8) = 0x12;
    *(u32*)(p + 0xC) = 0;
    *(void**)(p + 0x4) = lbl_1_data_3984;
    return self;
}
