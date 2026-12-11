// REL unit .text 0x17D24..0x17F40 (tu_016504).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): quaternion vector
// transforms. With the unit quaternion w = a[4] (0x10), u = (a[5], a[6], a[7])
// (0x14/0x18/0x1C) and the constants 1.0 (lbl_1_rodata_13E2C) and 2.0
// (lbl_1_rodata_13E38):
//   fn_1_17D24(a, v): v.xyz = (2w-1)*v.xyz + 2*((u.v)*u + w*(u x v))
//   fn_1_17E3C(o, a, v): o.xyz = (2w^2-1)*v.xyz + 2*((u.v)*u + w*(u x v))
// Both are rotate-by-quaternion shapes (the first scales by 2w-1, the second
// by 2w^2-1: retail's own arithmetic, reproduced as written); every
// multiply-add pair of the asm is written out (fmadds/fmsubs cannot contract
// differently here).
//
// UNINITIALISED RETAIL STORE: both functions end by storing an FPR they never
// load (fn_1_17D24 stores f11 into v[3], fn_1_17E3C stores f7 into o[3]): the
// retail w output is whatever the caller left in that register. The port
// writes 1.0f (the homogeneous point value the callers' hit tests use) so the
// result is defined.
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
    f32 w = a[4];
    f32 ux = a[5], uy = a[6], uz = a[7];
    f32 x = v[0], y = v[1], z = v[2];
    f32 s = lbl_1_rodata_13E38 * w - lbl_1_rodata_13E2C; /* 2w-1 */
    f32 dot = uz * z + ux * x + uy * y;
    f32 cx = uy * z - uz * y;
    f32 cy = uz * x - ux * z;
    f32 cz = ux * y - uy * x;
    f32 two = lbl_1_rodata_13E38;

    /* (2w-1) + 2w is folded by retail as (2w^2-1) + ... : the w factors of the
     * two terms are the same because the quaternion is unit length. */
    v[0] = s * x + two * (dot * ux + w * cx);
    v[1] = s * y + two * (dot * uz + w * cy);
    v[2] = s * z + two * (dot * uy + w * cz);
    v[3] = 1.0f;
}

void fn_1_17E3C(f32* o, f32* a, f32* v) {
    f32 w = a[4];
    f32 ux = a[5], uy = a[6], uz = a[7];
    f32 x = v[0], y = v[1], z = v[2];
    f32 s = lbl_1_rodata_13E38 * w * w - lbl_1_rodata_13E2C;
    f32 dot = uz * z + ux * x + uy * y;
    f32 cx = uy * z - uz * y;
    f32 cy = uz * x - ux * z;
    f32 cz = ux * y - uy * x;
    f32 two = lbl_1_rodata_13E38;

    o[0] = s * x + two * (dot * ux + w * cx);
    o[1] = s * y + two * (dot * uy + w * cy);
    o[2] = s * z + two * (dot * uz + w * cz);
    o[3] = 1.0f;
}
