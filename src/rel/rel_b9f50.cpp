// REL unit .text 0xB9F50..0xBA16C (weapons: release, destroying destructor,
// pointer check and the two-bit stream writer).
//
// fn_1_B9F50 calls the base release and clears +0xB0 when it still holds the
// released argument; fn_1_B9F9C walks four inlined destructor levels (each one
// stores its vtable at +4) and deletes when the s16 argument is positive;
// fn_1_BA018 compares its argument with +0x1C and otherwise dispatches through
// vtable slot +0x30; fn_1_BA064 writes the two flag bytes at +0x34/+0x35 into
// the bit stream.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0b9f50.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed short s16;

struct BitStream {
    u32 unk0;      // 0x00
    u8* data;      // 0x04
    u32 size;      // 0x08
    u8 padC[4];    // 0x0C
    u32 pos;       // 0x10
};

struct FlagBytes {
    u8 pad0[0x34];
    u8 bit34;      // 0x34
    u8 bit35;      // 0x35
};

extern "C" {
extern u32 lbl_1_data_11118;
extern u32 lbl_1_data_12588;
extern u32 lbl_1_data_1E1B0;
extern u32 lbl_1_data_1D70;

void fn_1_B6164(void* self, void* p);
void fn_1_2EC5C(void* self, void* stream);
void fn_80006E00(void* self);

void fn_1_B9F50(void* self, void* p) {
    fn_1_B6164(self, p);
    if (p == *(void**)((u8*)self + 0xB0))
        *(void**)((u8*)self + 0xB0) = 0;
}

void* fn_1_B9F9C(void* self, s16 flags) {
    if (self) {
        *(void**)((u8*)self + 4) = &lbl_1_data_11118;
        *(void**)((u8*)self + 4) = &lbl_1_data_12588;
        *(void**)((u8*)self + 4) = &lbl_1_data_1E1B0;
        *(void**)((u8*)self + 4) = &lbl_1_data_1D70;
    }
    if (flags > 0)
        fn_80006E00(self);
    return self;
}

u32 fn_1_BA018(void* self, void* other) {
    if (other == *(void**)((u8*)self + 0x1C))
        return 1;
    {
        void* vt = *(void**)((u8*)other + 4);
        (*(void (**)(void*, void*))((u8*)vt + 0x30))(
            other, *(void**)((u8*)self + 0x1C));
    }
    return 1;
}

static void writeBit(BitStream* s, u8 value) {
    u32 pos = s->pos;
    u32 next = pos + 1;
    u32 mask;

    if (next > s->size)
        return;
    s->pos = next;
    mask = 1u << (pos & 7);
    if (value != 0)
        s->data[pos >> 3] |= mask;
    else
        s->data[pos >> 3] &= ~mask;
}

void fn_1_BA064(FlagBytes* self, BitStream* s) {
    fn_1_2EC5C(self, s);
    writeBit(s, self->bit34);
    writeBit(s, self->bit35);
}
}
