// REL unit .text 0x13B1E0..0x13B2D4 (inside auto/tu_13b1e0): point-in-box test
// for an object whose matrix (+0x4, 16 floats) maps world points to box space;
// the box limits are at +0x44..+0x58 (x, y, z min/max).
//
// EQUIVALENT, not matching (see the equivalents list in docs/).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_800A66FC(float* m);
void fn_800A6E3C(float* dst, float* src);
void fn_800A82D4(int* status, float* dst, float* src);
void fn_800A8D9C(float* m, float* in, float* out, unsigned int count);
}

extern "C" int fn_1_13B1E0(char* self, float* p) {
    float m[16];
    float q[3];
    int status;
    fn_800A66FC(m);
    fn_800A6E3C(m, (float*)(self + 4));
    fn_800A82D4(&status, m, m);
    q[0] = p[0];
    q[1] = p[1];
    q[2] = p[2];
    fn_800A8D9C(m, q, q, 1);
    float* lim = (float*)(self + 0x44);
    if (q[0] < lim[0] || q[0] > lim[1])
        return 0;
    if (q[1] < lim[2] || q[1] > lim[3])
        return 0;
    if (q[2] < lim[4] || q[2] > lim[5])
        return 0;
    return 1;
}
