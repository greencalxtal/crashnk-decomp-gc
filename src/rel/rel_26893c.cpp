// REL unit .text 0x26893C..0x268C94: constructor.
// Calls fn_1_2325D4(self), stamps lbl_1_data_36280,
// zeroes word fields +0x1C..+0x100 and +0x1A0..+0x1F0
// (around fn_1_275CE0(self+0x50,&out1,&out2)), inits
// sub-objects at +0x1F4/+0x23C (0x80), stores farg0 at
// +0x14, out1 at +0x18/+0x194/+0x198, byte +0x184=0/+0x185=1,
// lbl_1_rodata_1A8EC at +0x190, ambient f31 at +0x19C,
// zeroes the +0x104..+0x180 blocks and +0xA4/+0x40,
// then fn_1_274794/fn_1_244A1C/fn_1_2756E8 inits.
// Returns self.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_36280[];
extern float lbl_1_rodata_1A8EC;

extern "C" {
void* fn_1_26893C(void* self, f32 farg0);
void fn_1_2325D4(void* self);
void fn_1_275CE0(void* self, f32* a, f32* b);
void fn_1_275F48(void* self, s32 size);
void fn_1_27647C(void* self, s32 size);
void fn_1_274794(void* self, s32 n);
void fn_1_244A1C(void* self, s32 n);
void fn_1_2756E8(void* self, s32 n);
}

extern "C" void* fn_1_26893C(void* self_, f32 farg0) {
    char* self = (char*)self_;
    fn_1_2325D4(self_);
    *(void**)(self + 0) = lbl_1_data_36280;
    *(void**)(self + 0x1C) = 0;
    *(void**)(self + 0x20) = 0;
    *(void**)(self + 0x24) = 0;
    *(void**)(self + 0x28) = 0;
    *(void**)(self + 0x2C) = 0;
    *(void**)(self + 0x30) = 0;
    *(void**)(self + 0x34) = 0;
    *(void**)(self + 0x38) = 0;
    *(void**)(self + 0x3C) = 0;
    *(void**)(self + 0x44) = 0;
    *(void**)(self + 0x48) = 0;
    *(void**)(self + 0x4C) = 0;
    f32 out1;
    f32 out2;
    fn_1_275CE0(self + 0x50, &out1, &out2);
    *(void**)(self + 0x5C) = 0;
    *(void**)(self + 0x60) = 0;
    *(void**)(self + 0x64) = 0;
    *(void**)(self + 0x68) = 0;
    *(void**)(self + 0x6C) = 0;
    *(void**)(self + 0x70) = 0;
    *(void**)(self + 0x74) = 0;
    *(void**)(self + 0x78) = 0;
    *(void**)(self + 0x7C) = 0;
    *(void**)(self + 0x80) = 0;
    *(void**)(self + 0x84) = 0;
    *(void**)(self + 0x88) = 0;
    *(void**)(self + 0x8C) = 0;
    *(void**)(self + 0x90) = 0;
    *(void**)(self + 0x94) = 0;
    *(void**)(self + 0x98) = 0;
    *(void**)(self + 0x9C) = 0;
    *(void**)(self + 0xA0) = 0;
    *(void**)(self + 0xB0) = 0;
    *(void**)(self + 0xB4) = 0;
    *(void**)(self + 0xB8) = 0;
    *(void**)(self + 0xBC) = 0;
    *(void**)(self + 0xC0) = 0;
    *(void**)(self + 0xC4) = 0;
    *(void**)(self + 0xC8) = 0;
    *(void**)(self + 0xCC) = 0;
    *(void**)(self + 0xD0) = 0;
    *(void**)(self + 0xD4) = 0;
    *(void**)(self + 0xD8) = 0;
    *(void**)(self + 0xDC) = 0;
    *(void**)(self + 0xE0) = 0;
    *(void**)(self + 0xE4) = 0;
    *(void**)(self + 0xE8) = 0;
    *(void**)(self + 0xEC) = 0;
    *(void**)(self + 0xF0) = 0;
    *(void**)(self + 0xF4) = 0;
    *(void**)(self + 0xF8) = 0;
    *(void**)(self + 0xFC) = 0;
    *(void**)(self + 0x100) = 0;
    *(void**)(self + 0x1A0) = 0;
    *(void**)(self + 0x1A4) = 0;
    *(void**)(self + 0x1A8) = 0;
    *(void**)(self + 0x1AC) = 0;
    *(void**)(self + 0x1B0) = 0;
    *(void**)(self + 0x1B4) = 0;
    *(void**)(self + 0x1B8) = 0;
    *(void**)(self + 0x1BC) = 0;
    *(void**)(self + 0x1C0) = 0;
    *(void**)(self + 0x1C4) = 0;
    *(void**)(self + 0x1C8) = 0;
    *(void**)(self + 0x1CC) = 0;
    *(void**)(self + 0x1D0) = 0;
    *(void**)(self + 0x1D4) = 0;
    *(void**)(self + 0x1D8) = 0;
    *(void**)(self + 0x1DC) = 0;
    *(void**)(self + 0x1E0) = 0;
    *(void**)(self + 0x1E4) = 0;
    *(void**)(self + 0x1E8) = 0;
    *(void**)(self + 0x1EC) = 0;
    *(void**)(self + 0x1F0) = 0;
    fn_1_275F48(self + 0x1F4, 0x80);
    fn_1_27647C(self + 0x23C, 0x80);
    *(f32*)(self + 0x14) = farg0;
    *(f32*)(self + 0x18) = out1;
    *(u8*)(self + 0x184) = 0;
    *(u8*)(self + 0x185) = 1;
    *(f32*)(self + 0x190) = lbl_1_rodata_1A8EC;
    *(f32*)(self + 0x194) = out1;
    *(f32*)(self + 0x198) = out1;
    f32 ambient;
    *(f32*)(self + 0x19C) = ambient;
    *(void**)(self + 0xA4) = 0;
    *(void**)(self + 0x40) = 0;
    for (s32 base = 0; base < 0x80; base += 0x40) {
        for (s32 off = 0x104; off <= 0x140; off += 4) {
            *(void**)(self + base + off) = 0;
        }
    }
    *(void**)(self + 0xA8) = 0;
    *(void**)(self + 0xAC) = 0;
    fn_1_274794(self + 0x1C4, 0x32);
    fn_1_244A1C(self + 0x1D0, 0x32);
    fn_1_244A1C(self + 0x1DC, 0x10);
    fn_1_2756E8(self + 0x1E8, 0x10);
    return self_;
}
