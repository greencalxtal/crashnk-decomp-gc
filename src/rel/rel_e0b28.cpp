// REL unit .text 0xE0B28..0xE0D9C (weapons: emitter event submit).
//
// fn_1_E0B28 runs the fn_1_E08C0 base update, reads two bits from the stream,
// submits the position event through fn_1_1031B8, and when the second bit is
// clear creates the sound stream with fn_1_68E30 (scale picked by the +0x2C
// byte and the first bit from the 0x7C/0x80 and 0x4D0/0x4D4 radii), feeds it
// position/orientation and a 3-float scale, and finalises it through the
// fn_1_6C* stream calls. The second bit set clears +0x30 and returns.
// Retail also contains an unreachable block after the second bit test (the
// same CR0 is branched on twice, so the 0x228/0x22C path never runs); only the
// reachable behaviour is reproduced here.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e0b28.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Stream {
    u8 pad0[4];
    u8* data;      // 0x04
    u8 pad8[4];
    u32 index;     // 0x0C
    u32 count;     // 0x10
};

struct Self {
    u8 pad0[0x10];
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 z;         // 0x18
    f32 o1C;       // 0x1C
    f32 o20;       // 0x20
    f32 o24;       // 0x24
    u8 pad28[0x2C - 0x28];
    u8 b2C;        // 0x2C
    u8 pad2D[3];
    void* stream;  // 0x30
};

struct Radii {
    u8 pad0[0x7C];
    f32 f7C;       // 0x7C
    f32 f80;       // 0x80
    u8 pad84[0x4D0 - 0x84];
    f32 f4D0;      // 0x4D0
    f32 f4D4;      // 0x4D4
};

extern "C" {
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_16CB0;
extern Radii* lbl_1_bss_3ECE4;
extern char lbl_1_data_125C8[];
extern f32 lbl_1_rodata_15820;
extern f32 lbl_1_rodata_15824;

void fn_1_E08C0(Self* self, Stream* stream);
s32 fn_1_1031B8(void* mgr, char* event, f32* pos, s32 a, s32 b, f32 c,
                f32 d);
void* fn_1_68E30(void* pool, char* name, s32 a, s32 b);
void fn_1_6C33C(void* stream, f32* vec);
void fn_1_6C3A8(void* stream, void* vec);
void* fn_1_6C4B4(void* stream);
void fn_1_6C4C0(void* stream);
void fn_1_6C160(void* stream, s32 a, s32 b);
s32 fn_1_6C2FC(void* stream, s32 a);
void fn_1_6C620(void* stream, s32 a);
void fn_1_6C0D8(void* stream);
void fn_800A70F4(void* m, f32* vec);

static inline u8 readBit(Stream* s) {
    u32 bit = s->index;
    if (bit + 1 > s->count)
        return 0;
    s->index = bit + 1;
    return ((1 << (bit & 7)) & s->data[bit >> 3]) != 0;
}

void fn_1_E0B28(Self* self, Stream* stream) {
    fn_1_E08C0(self, stream);
    u8 b1 = readBit(stream);
    u8 b2 = readBit(stream);

    fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_125C8,
                (f32*)((u8*)self + 0x10), 0, 0, lbl_1_rodata_15820,
                lbl_1_rodata_15824);
    if (b2 != 0) {
        self->stream = 0;
        return;
    }

    f32 scale;
    if (self->b2C == 0)
        scale = b1 != 0 ? lbl_1_bss_3ECE4->f4D0 : lbl_1_bss_3ECE4->f7C;
    else
        scale = b1 != 0 ? lbl_1_bss_3ECE4->f4D4 : lbl_1_bss_3ECE4->f80;

    self->stream = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_125C8 + 0x28, 0, 0);
    fn_1_6C33C(self->stream, (f32*)((u8*)self + 0x10));
    fn_1_6C3A8(self->stream, (void*)((u8*)self + 0x1C));
    f32 s[3];
    s[0] = scale;
    s[1] = scale;
    s[2] = scale;
    void* m = fn_1_6C4B4(self->stream);
    fn_800A70F4(m, s);
    fn_1_6C4C0(self->stream);
    fn_1_6C160(self->stream, 0, 0);
    fn_1_6C620(self->stream, fn_1_6C2FC(self->stream, 0));
    fn_1_6C0D8(self->stream);
}
}
