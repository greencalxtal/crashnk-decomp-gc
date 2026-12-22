// REL unit .text 0x51770..0x5182C (front end): three flag tests of the player
// input helper (see rel_5153c.cpp) and the allocator of a 0x64-byte record
// array.
//
// Names are local placeholders: only offsets and constants are verified from
// retail (build/GCNE7D/main_rel/asm/auto/tu_051770.s).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Flags {
    u32 pad0;
    u32 word4;  // 0x04
    u32 word8;  // 0x08
};

struct Helper {
    u32 pad0[2];
    Flags* flags;  // 0x08
};

extern "C" char lbl_1_data_B24C[];  // empty string

struct Record {
    const char* names[5][3];  // 0x00
    s32 x3C;
    s32 x40;
    s32 x44;
    s32 x48;
    s32 x4C;
    s32 x50;
    s32 x54;
    s32 x58;
    s32 x5C;
    s32 x60;

    void reset() {
        x4C = 0;
        x60 = 0;
        x5C = 0;
        x58 = 0;
        x54 = 0;
        x50 = 0;
        x48 = 0;
        x3C = 0;
        x44 = -1;
        x40 = -1;
        for (s32 i = 0; i < 3; i++) {
            names[0][i] = lbl_1_data_B24C;
            names[1][i] = lbl_1_data_B24C;
            names[2][i] = lbl_1_data_B24C;
            names[3][i] = lbl_1_data_B24C;
            names[4][i] = lbl_1_data_B24C;
        }
    }
};

struct RecordPool {
    u8 pad00[0x24];
    Record* records;  // 0x24
    s32 count;        // 0x28
};

extern "C" {
u32 fn_1_51770(Helper* self) {
    return (self->flags->word4 >> 10) & 1;
}

u32 fn_1_51780(Helper* self) {
    return (self->flags->word8 >> 11) & 1;
}

u32 fn_1_51790(Helper* self) {
    return (self->flags->word4 >> 11) & 1;
}

Record* fn_1_517A0(RecordPool* self) {
    self->records[self->count].reset();
    return &self->records[self->count++];
}
}
