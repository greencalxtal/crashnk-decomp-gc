// REL unit .text 0xBE7EC..0xBE958 (weapons: two-bit stream writer).
//
// fn_1_BE7EC clears the two handles at +0xB0/+0xB8 when they equal the id
// passed in, after running fn_1_B6164(this, id).
// fn_1_BE850 writes two bits into the bit stream at arg1: the bit index is
// arg1+0x10, the capacity arg1+8, the buffer pointer arg1+4; the value comes
// from the bytes at self+0xB4 (first bit) and self+0xB5 (second bit). After
// fn_1_B6BB8(this, stream), each bit only advances the index when it fits,
// setting (flag != 0) or clearing (flag == 0) bit (index & 7) of
// buffer[index >> 3].
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0be7ec.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct BitStream {
    u8 pad0[4];
    u8* buffer;  // 0x04
    u32 count;   // 0x08
    u8 pad0C[4];
    u32 bit;     // 0x10
};

extern "C" {
void fn_1_B6164(void* self, s32 id);
void fn_1_B6BB8(void* self, BitStream* stream);

void fn_1_BE7EC(void* self, u32 id) {
    fn_1_B6164(self, id);
    if (id == *(u32*)((char*)self + 0xB0)) {
        *(u32*)((char*)self + 0xB0) = 0;
    } else if (id == *(u32*)((char*)self + 0xB8)) {
        *(u32*)((char*)self + 0xB8) = 0;
    }
}

void fn_1_BE850(void* self, BitStream* stream) {
    u32 bit;
    u8 value;

    fn_1_B6BB8(self, stream);

    bit = stream->bit;
    value = *(u8*)((char*)self + 0xB4);
    if (bit + 1 <= stream->count) {
        stream->bit = bit + 1;
        if (value != 0) {
            stream->buffer[bit >> 3] |= 1 << (bit & 7);
        } else {
            stream->buffer[bit >> 3] &= ~(1 << (bit & 7));
        }
    }

    bit = stream->bit;
    value = *(u8*)((char*)self + 0xB5);
    if (bit + 1 <= stream->count) {
        stream->bit = bit + 1;
        if (value != 0) {
            stream->buffer[bit >> 3] |= 1 << (bit & 7);
        } else {
            stream->buffer[bit >> 3] &= ~(1 << (bit & 7));
        }
    }
}
}
