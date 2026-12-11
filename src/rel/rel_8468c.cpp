// REL unit .text 0x8468C..0x846CC (inside auto/tu_0844d0): guarded table
// access: byte at (row-2)*0xF + column - 1 of the object at self+4, and
// whether fn_1_84000 returned zero as a byte.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int fn_1_84000(void* obj, int index);

int fn_1_8468C(char* self, int row, int column);
}

int fn_1_8468C(char* self, int row, int column) {
    int r = fn_1_84000(*(void**)(self + 4), column + (row - 2) * 0xF - 1);
    return (unsigned char)r == 0;
}
