// REL unit .text 0x179A40..0x179B38 (fn_1_179A40): table cell lookup.
// Validates the inner table header magic against the word at
// lbl_1_data_1E2C0, loads the packed cell at
// items[arg2 + arg1*header.width], and returns values + cell.off when
// the cell type byte is 5, otherwise 0 (the multi-case switch returns
// 0 for every other type, with the default also clearing the result).
//
// EQUIVALENT: same calls/loads and switch; the packed cell is
// type:8 | offset:24 (type in the top byte, offset in the low 24
// bits), and only type 5 returns values + offset.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed long s32;

struct Header {
    u32 magic;        // +0x00
    u32 pad04;        // +0x04
    u32 width;        // +0x08
};

struct Inner {
    u8 pad00[0x0C];
    Header* header;   // +0x0C
    u32* items;       // +0x10
    char* values;     // +0x14
};

struct Obj {
    u8 pad00[4];
    Inner* inner;     // +0x04
};

struct Cell {
    u32 word;
};

extern u32 lbl_1_data_1E2C0;

extern "C" s32 fn_1_179A40(Obj* obj, s32 arg1, s32 arg2) {
    u8 ok = 0;
    Inner* inner = obj->inner;
    if (inner != 0 && lbl_1_data_1E2C0 == inner->header->magic) {
        ok = 1;
    }
    if (ok == 0) {
        return 0;
    }
    u32 word = inner->items[arg2 + arg1 * inner->header->width];
    s32 result = (s32)(inner->values + (word & 0x00FFFFFFu));
    if ((s8)(word >> 24) == 5)
        return result;
    return 0;
}
