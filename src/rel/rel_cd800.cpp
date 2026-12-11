// REL unit .text 0xCD800..0xCD874 (weapons: vector-to-matrix helper, hot
// census function; inside auto unit tu_0cc634, the rest stays auto).
//
// fn_1_CD800 copies the four floats of the input vector to the output and
// then stores the vector three times into a local 0x40-byte scratch area
// (rows at +0x8, +0x18, +0x28) with the negated fourth component in the last
// row. Retail also reads the uninitialised stack word at +0x14 of its frame
// into the scratch +0x24 slot; that value is undefined, so this writes 0.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0cc634.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef float f32;

extern "C" void fn_1_CD800(f32* out, f32* in) {
    f32 x = in[0];
    f32 y = in[1];
    f32 z = in[2];
    f32 w = in[3];
    volatile f32 scratch[16];

    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
    scratch[0] = x;
    scratch[1] = y;
    scratch[2] = z;
    scratch[4] = x;
    scratch[5] = y;
    scratch[6] = z;
    scratch[7] = 0.0f;  // retail reads the uninitialised frame word here
    scratch[8] = x;
    scratch[9] = y;
    scratch[10] = z;
    scratch[11] = w;
}
