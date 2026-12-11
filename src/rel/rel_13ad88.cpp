// REL unit .text 0x13AD88..0x13AE44 (inside auto/tu_13a70c): test a point
// against three plane slabs (distance between the min and max pair).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_13AD88(char* self, float* vector) {
    float x = vector[0];
    float y = vector[1];
    float z = vector[2];
    float d0 = *(float*)(self + 0x4) * x + *(float*)(self + 0x8) * y + *(float*)(self + 0xC) * z;
    if (d0 < *(float*)(self + 0x28) || d0 > *(float*)(self + 0x2C)) {
        return 0;
    }
    float d1 = *(float*)(self + 0x10) * x + *(float*)(self + 0x14) * y + *(float*)(self + 0x18) * z;
    if (d1 < *(float*)(self + 0x30) || d1 > *(float*)(self + 0x34)) {
        return 0;
    }
    float d2 = *(float*)(self + 0x1C) * x + *(float*)(self + 0x20) * y + *(float*)(self + 0x24) * z;
    if (d2 < *(float*)(self + 0x38) || d2 > *(float*)(self + 0x3C)) {
        return 0;
    }
    return 1;
}
