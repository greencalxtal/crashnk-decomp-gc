// REL unit .text 0x1D8070..0x1D80B0 (GUI vector forwarding, from tu_1d8070).
//
// Copies the 3-float vector at arg1 into a local and forwards it to
// fn_1_1D80B0 with flag 1.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef float f32;

struct Vec3 {
    f32 x;                          // 0x00
    f32 y;                          // 0x04
    f32 z;                          // 0x08
};

extern "C" {
int fn_1_1D80B0(void* self, Vec3* v, int flag);

int fn_1_1D8070(void* self, Vec3* v) {
    Vec3 tmp;
    tmp.y = v->y;
    tmp.x = v->x;
    tmp.z = v->z;
    return fn_1_1D80B0(self, &tmp, 1);
}
}
