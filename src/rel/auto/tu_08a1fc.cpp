// main_rel unit .text 0x8A1FC-0x8A268
// Object init: owner at +0, vtable at +4, flag bytes +8..+0x10, three floats
// at +0x14..+0x1C. Returns self.
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
#define FLD(p, off, T) (*(T*)((u8*)(p) + (off)))

extern "C" {
extern char lbl_1_data_F7A0[];
extern f32 lbl_1_rodata_14AB8;
extern f32 lbl_1_rodata_14ABC;
extern f32 lbl_1_rodata_14AC0;
}

extern "C" void* fn_1_8A1FC(void* self, void* owner) {
    FLD(self, 0x0, void*) = owner;
    FLD(self, 0x4, void*) = lbl_1_data_F7A0;
    FLD(self, 0x8, u8) = 0;
    FLD(self, 0x9, u8) = 0;
    FLD(self, 0xA, u8) = 1;
    FLD(self, 0xB, u8) = 0;
    FLD(self, 0xC, u8) = 0;
    FLD(self, 0xD, u8) = 0;
    FLD(self, 0xE, u8) = 0;
    FLD(self, 0xF, u8) = 0;
    FLD(self, 0x10, u8) = 0;
    FLD(self, 0x14, f32) = lbl_1_rodata_14AB8;
    FLD(self, 0x18, f32) = lbl_1_rodata_14ABC;
    FLD(self, 0x1C, f32) = lbl_1_rodata_14AC0;
    return self;
}
