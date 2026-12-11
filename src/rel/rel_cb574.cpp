// REL unit .text 0xCB574..0xCB7C8 (weapons: state serialisation).
//
// fn_1_CB574 writes one weapon state to the bit stream: the position minus the
// transformed offset from the lbl_1_bss_27C0 manager (+0x50), a 2-float
// orientation, two 8-bit fields, two single-bit flags, a 3-bit field and one
// more bit. The bit writer keeps a bit index at +0x10 and a capacity at +8 and
// sets or clears one bit of the byte buffer at +4.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0cb574.s).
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
    u32 cap;       // 0x08
    u8 padC[4];
    u32 bit;       // 0x10
};

extern "C" {
extern void* lbl_1_bss_27C0;
extern f32 lbl_1_rodata_154E8;
extern f32 lbl_1_rodata_15514;
extern f32 lbl_1_rodata_15518;
extern f32 lbl_1_rodata_1551C;

void fn_1_AE61C(f32* out, void* arg);
void fn_1_28194(void* stream, f32* data, u32 len, f32 a, f32 b);
void fn_1_CAEC4(f32* out, f32* in);
void fn_1_2EDA4(void* stream, f32* data, u32 len, f32 a, f32 b);
void fn_1_AA38(void* stream, s32 value, s32 bits);

static inline void writeBit(Stream* s, u8 v) {
    u32 bit = s->bit;
    if (bit + 1 <= s->cap) {
        s->bit = bit + 1;
        if (v != 0)
            s->data[bit >> 3] |= 1 << (bit & 7);
        else
            s->data[bit >> 3] &= ~(1 << (bit & 7));
    }
}

void fn_1_CB574(void* self, Stream* stream) {
    f32 p[3];
    f32 off[3];
    f32 q[2];

    p[0] = *(f32*)((u8*)self + 0x10);
    p[1] = *(f32*)((u8*)self + 0x14);
    p[2] = *(f32*)((u8*)self + 0x18);
    fn_1_AE61C(off, *(void**)((u8*)lbl_1_bss_27C0 + 0x50));
    p[0] -= off[0];
    p[1] -= off[1];
    p[2] -= off[2];
    fn_1_28194(stream, p, 0x10, lbl_1_rodata_15514, lbl_1_rodata_15518);

    fn_1_CAEC4(q, (f32*)((u8*)self + 0x84));
    fn_1_2EDA4(stream, q, 8, lbl_1_rodata_1551C, lbl_1_rodata_154E8);

    fn_1_AA38(stream, *(s32*)((u8*)self + 0x40), 8);
    fn_1_AA38(stream, *(s32*)((u8*)self + 0x3C), 8);
    writeBit(stream, *(u8*)((u8*)self + 0xA8));
    writeBit(stream, *(u8*)((u8*)self + 0xA9));
    fn_1_AA38(stream, *(s32*)((u8*)self + 0xAC), 3);
    writeBit(stream, *(u8*)((u8*)self + 0xB4));
}
}
