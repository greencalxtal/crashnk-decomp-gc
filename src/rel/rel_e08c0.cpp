// REL unit .text 0xE08C0..0xE0A00 (weapons: emitter position/stream update).
//
// fn_1_E08C0 reads a transformed offset from the engine global
// (lbl_1_bss_28B0 + 0x17C), submits the position block to the stream, adds the
// offset to +0x10..+0x18, submits the orientation block at +0x1C and stores
// one bit read from the stream at +0x2C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e08c0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef float f32;

struct Stream {
    u8 pad0[4];
    u8* data;      // 0x04
    u8 pad8[4];
    u32 index;     // 0x0C
    u32 count;     // 0x10
};

struct Emitter {
    u8 pad0[0x10];
    f32 posX;      // 0x10
    f32 posY;      // 0x14
    f32 posZ;      // 0x18
    f32 mat[4];    // 0x1C
    u8 flag;       // 0x2C
};

extern "C" {
extern void* lbl_1_bss_28B0;
extern f32 lbl_1_rodata_15810;
extern f32 lbl_1_rodata_15814;
extern f32 lbl_1_rodata_15818;
extern f32 lbl_1_rodata_1581C;

void fn_1_AE61C(f32* out, void* arg);
void fn_1_28A70(void* stream, f32* data, u32 len, f32 a, f32 b);
void fn_1_62AC0(void* stream, f32* out, u32 len, f32 a, f32 b);

void fn_1_E08C0(Emitter* self, Stream* stream) {
    f32 offset[3];
    f32 v[4];

    fn_1_AE61C(offset, *(void**)((u8*)lbl_1_bss_28B0 + 0x17C));
    fn_1_28A70(stream, v, 0x10, lbl_1_rodata_15810, lbl_1_rodata_15814);
    self->posX = v[0] + offset[0];
    self->posY = v[1] + offset[1];
    self->posZ = v[2] + offset[2];
    fn_1_62AC0(stream, self->mat, 8, lbl_1_rodata_15818, lbl_1_rodata_1581C);

    u32 bit = stream->index;
    if (bit + 1 > stream->count) {
        self->flag = 0;
    } else {
        stream->index = bit + 1;
        self->flag = ((1 << (bit & 7)) & stream->data[bit >> 3]) != 0;
    }
}
}
