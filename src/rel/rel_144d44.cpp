// REL unit .text 0x144D44..0x144D74: four byte setters at +0x14..+0x17 that
// return 1 (the fn_1_13BC3C shape with other offsets).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" int fn_1_144D44(u8* self, u8 value) {
    self[0x14] = value;
    return 1;
}

extern "C" int fn_1_144D50(u8* self, u8 value) {
    self[0x15] = value;
    return 1;
}

extern "C" int fn_1_144D5C(u8* self, u8 value) {
    self[0x16] = value;
    return 1;
}

extern "C" int fn_1_144D68(u8* self, u8 value) {
    self[0x17] = value;
    return 1;
}
