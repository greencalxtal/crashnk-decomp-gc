// REL unit .text 0x17D24..0x17F40 (tu_016504).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): quaternion vector rotation.
// The quaternion is w = a[0] (0x0) and u = (a[4], a[5], a[6]) (0x10/0x14/0x18):
//   v' = (2w^2-1)*v + 2*((u.v)*u + w*(u x v))
// fn_1_17D24(a, v) rotates v in place; fn_1_17E3C(o, a, v) writes to o. The
// constants are 1.0 (lbl_1_rodata_13E2C) and 2.0 (lbl_1_rodata_13E38).
//
// UNINITIALISED RETAIL STORE: both functions end by storing an FPR they never
// load (fn_1_17D24 stores f11 into v[3], fn_1_17E3C stores f7 into o[3]): the
// retail w output is whatever the caller left in that register. The port
// writes 1.0f so the result is defined.
//
// Names are local placeholders: only offsets and arithmetic are from retail.

typedef float f32;

extern "C" {
extern f32 lbl_1_rodata_13E2C;
extern f32 lbl_1_rodata_13E38;

void fn_1_17D24(f32* a, f32* v);
void fn_1_17E3C(f32* o, f32* a, f32* v);
}

void fn_1_17D24(f32* a, f32* v) {
    f32 w = a[0];
    f32 ux = a[4], uy = a[5], uz = a[6];
    f32 x = v[0], y = v[1], z = v[2];
    f32 two = lbl_1_rodata_13E38;
    f32 s = two * w * w - lbl_1_rodata_13E2C;
    f32 dot = uz * z + ux * x + uy * y;
    f32 cx = uy * z - uz * y;
    f32 cy = uz * x - ux * z;
    f32 cz = ux * y - uy * x;

    v[0] = s * x + two * (dot * ux + w * cx);
    v[1] = s * y + two * (dot * uy + w * cy);
    v[2] = s * z + two * (dot * uz + w * cz);
    v[3] = 1.0f;
}

void fn_1_17E3C(f32* o, f32* a, f32* v) {
    f32 w = a[0];
    f32 ux = a[4], uy = a[5], uz = a[6];
    f32 x = v[0], y = v[1], z = v[2];
    f32 two = lbl_1_rodata_13E38;
    f32 s = two * w * w - lbl_1_rodata_13E2C;
    f32 dot = uz * z + ux * x + uy * y;
    f32 cx = uy * z - uz * y;
    f32 cy = uz * x - ux * z;
    f32 cz = ux * y - uy * x;

    o[0] = s * x + two * (dot * ux + w * cx);
    o[1] = s * y + two * (dot * uy + w * cy);
    o[2] = s * z + two * (dot * uz + w * cz);
    o[3] = 1.0f;
}
