// REL unit .text 0x179E94..0x179F34 (inside auto/tu_1798b0): range check and
// table lookup on the descriptor at +4, returning whether the entry's
// type (its top byte) is zero, i.e. an empty cell.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Cell {
    unsigned off : 24;
    signed char type;
};

static inline Cell unpackCell(unsigned word) {
    Cell c;
    c.type = word >> 24;
    c.off = word;
    return c;
}

extern "C" void* lbl_1_data_1E2C0;

extern "C" bool fn_1_179E94(char* self, int row, int col) {
    char* owner = *(char**)(self + 4);
    bool found = false;
    if (owner != 0) {
        char* desc = *(char**)(owner + 0xC);
        if (lbl_1_data_1E2C0 == *(void**)desc)
            found = true;
    }
    if (!found)
        return false;
    int stride = *(int*)(*(char**)(owner + 0xC) + 8);
    if (col >= stride)
        return true;
    Cell cell = unpackCell(*(unsigned*)(*(char**)(owner + 0x10) + (col + row * stride) * 4));
    return cell.type == 0;
}
