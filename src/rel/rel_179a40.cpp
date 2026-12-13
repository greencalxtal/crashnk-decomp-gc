// REL unit .text 0x179A40..0x179B38 (fn_1_179A40): table cell lookup.
// Validates the inner table header magic against the word at
// lbl_1_data_1E2C0, loads the packed cell at
// items[arg2 + arg1*header.width], and returns values + cell.off when
// the cell type byte is 5, otherwise 0 (the multi-case switch returns
// 0 for every other type, with the default also clearing the result).
//
// EQUIVALENT: same calls/loads and switch; GC/2.7 stores the packed
// cell word directly where retail assigns it through the bitfield
// struct bytewise (stb+rlwimi), and reads the type byte from the
// first stack copy instead of the second.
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
    u32 off : 24;
    u32 type : 8;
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
    u32 cellWord = inner->items[arg2 + arg1 * inner->header->width];
    Cell cell = *(Cell*)&cellWord;
    Cell cell2 = cell;
    s32 result = (s32)(inner->values + cell2.off);
    switch ((s8)cell2.type) {
    case 1:
        return 0;
    case 3:
        return 0;
    default:
        result = 0;
    case 5:
        return result;
    case 4:
        return 0;
    case 2:
        return 0;
    case 0:
        return 0;
    }
}
