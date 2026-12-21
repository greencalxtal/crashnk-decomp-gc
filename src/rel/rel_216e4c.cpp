// REL unit .text 0x216E4C..0x216FA4 (inside auto/tu_216e4c).
//
// AX FX reverb (Dpl2) block embedded at +0xA4 of the owner object.
//   fn_1_216E4C: when the +0x08 bit 0x10 (parameters dirty) is set, load the
//     5-float parameter row for the +0x60 index (0x14-byte rows at
//     lbl_1_rodata_17798) into +0x2FC..+0x30C, refresh the reverb with
//     fn_80194AE0 and (re)register AXFXReverbHiCallbackDpl2 as the aux-A
//     callback when none is registered yet; a zero index unregisters it
//     instead. Either way +0x310 takes the index, then fn_1_213C84 runs.
//   fn_1_216F14: init. Registers the two local callbacks with fn_80193C8C,
//     clears +0x2F8, sets the 5 parameter floats to {0, 1, 0, 0, 0} (from
//     lbl_1_rodata_177E8 / 177EC), initialises the reverb block, drops the
//     aux-A callback and returns 1.
//
// Names are local placeholders: only offsets, call targets and the field
// layout are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern "C" {
void AXRegisterAuxACallback(void (*callback)(void*, void*), void* context);
void AXFXReverbHiInitDpl2(void* reverb);
void AXFXReverbHiCallbackDpl2(void* a, void* b);
void fn_80194AE0(void* reverb);
void fn_80193C8C(void (*a)(), void (*b)());
void fn_1_213C84(void* self);
void fn_1_216DEC();
void fn_1_216E0C();

extern char lbl_1_rodata_17798[];
extern f32 lbl_1_rodata_177E8;
extern f32 lbl_1_rodata_177EC;
}

struct FxReverb {
    u8 pad00[8];
    u32 f08;        // 0x08 flags, bit 0x10 = parameters dirty
    u8 pad0C[0x54];
    s32 f60;        // 0x60 parameter-row index (0 = off)
    u8 pad64[0x40];
    u8 f0A4[0x254]; // 0xA4 AX reverb block handed to the AX callbacks
    u8 f2F8;        // 0x2F8
    u8 pad2F9[3];
    f32 f2FC;       // 0x2FC
    f32 f300;       // 0x300
    f32 f304;       // 0x304
    f32 f308;       // 0x308
    f32 f30C;       // 0x30C
    s32 f310;       // 0x310 index last applied (non-zero = callback registered)
};

extern "C" void fn_1_216E4C(FxReverb* self) {
    if (self->f08 & 0x10) {
        if (self->f60 == 0) {
            if (self->f310 != 0) {
                AXRegisterAuxACallback(0, 0);
            }
        } else {
            f32* row = (f32*)(lbl_1_rodata_17798 + self->f60 * 0x14);
            f32 a = row[0];
            f32 b = row[1];
            self->f2FC = a;
            f32 c = row[2];
            self->f300 = b;
            f32 d = row[3];
            self->f304 = c;
            f32 e = row[4];
            self->f308 = d;
            self->f30C = e;
            fn_80194AE0(self->f0A4);
            if (self->f310 == 0) {
                AXRegisterAuxACallback(AXFXReverbHiCallbackDpl2, self->f0A4);
            }
        }
        self->f310 = self->f60;
    }
    fn_1_213C84(self);
}

extern "C" int fn_1_216F14(FxReverb* self) {
    fn_80193C8C(fn_1_216DEC, fn_1_216E0C);
    self->f2F8 = 0;
    f32 zero = lbl_1_rodata_177E8;
    f32 one = lbl_1_rodata_177EC;
    self->f304 = zero;
    self->f30C = zero;
    self->f308 = zero;
    self->f2FC = zero;
    self->f300 = one;
    AXFXReverbHiInitDpl2(self->f0A4);
    AXRegisterAuxACallback(0, 0);
    self->f310 = 0;
    return 1;
}
