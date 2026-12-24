// main_rel unit .text 0xC3B54-0xC4230
// Weapons, items, power-ups. fn_1_C3B54: per-frame timed lerp of the emitter
// vector (+0x78 ramp, +0x74 countdown, vptr at +4). fn_1_C3D10: builds the
// cubic Hermite coefficients (+0x80..+0xBC) from a 4x4 control matrix.
// fn_1_C40DC: evaluates that cubic at t into a 4-float out.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

extern "C" {
void fn_1_C2BB8(void* self);
void fn_1_C35D8(f32* out, void* a, void* b, s32 zero, void* c, f32 f);
void fn_1_C40DC(void* self, f32* out, f32 t);
void fn_1_C3D10(void* self, void* in);
void fn_1_C3B54(void* self);
extern void* lbl_1_bss_84C0;
}

extern "C" void fn_1_C40DC(void* self, f32* out, f32 t) {
    const char* s = (const char*)self;
    f32 t2 = t * t;
    f32 t3 = t * t2;
    out[0] = *(const f32*)(s + 0xB0);
    out[1] = *(const f32*)(s + 0xB4);
    out[2] = *(const f32*)(s + 0xB8);
    out[3] = *(const f32*)(s + 0xBC);
    out[0] += *(const f32*)(s + 0xA0) * t;
    out[1] += *(const f32*)(s + 0xA4) * t;
    out[2] += *(const f32*)(s + 0xA8) * t;
    out[0] += *(const f32*)(s + 0x90) * t2;
    out[1] += *(const f32*)(s + 0x94) * t2;
    out[2] += *(const f32*)(s + 0x98) * t2;
    out[0] += *(const f32*)(s + 0x80) * t3;
    out[1] += *(const f32*)(s + 0x84) * t3;
    out[2] += *(const f32*)(s + 0x88) * t3;
}

extern "C" void fn_1_C3D10(void* self, void* in) {
    const f32* p = (const f32*)in;
    f32* o = (f32*)((char*)self + 0x80);
    f32 x0 = p[0], y0 = p[1], z0 = p[2];
    f32 x1 = p[4], y1 = p[5], z1 = p[6], w1 = p[7];
    f32 x2 = p[8], y2 = p[9], z2 = p[10];
    f32 x3 = p[12], y3 = p[13], z3 = p[14];

    // Tangents m1 = 0.5 (P2 - P0) and m2 = 0.5 (P3 - P1), per component.
    f32 t;
    t = ((x1 - x0) + x2) - x1;
    f32 m1x = t * 0.5f;
    t = ((y1 - y0) + y2) - y1;
    f32 m1y = t * 0.5f;
    t = ((z1 - z0) + z2) - z1;
    f32 m1z = t * 0.5f;
    t = ((x2 - x1) + x3) - x2;
    f32 m2x = t * 0.5f;
    t = ((y2 - y1) + y3) - y2;
    f32 m2y = t * 0.5f;
    t = ((z2 - z1) + z3) - z2;
    f32 m2z = t * 0.5f;

    // Same order as retail: store the control values, then scale and accumulate in place.
    o[12] = x1;
    o[13] = y1;
    o[14] = z1;
    o[15] = w1;
    o[8] = m1x;
    o[9] = m1y;
    o[10] = m1z;
    o[11] = w1;
    o[4] = x1;
    o[5] = y1;
    o[6] = z1;
    o[7] = w1;
    o[4] *= -3.0f;
    o[5] *= -3.0f;
    o[6] *= -3.0f;
    o[4] += x2 * 3.0f;
    o[5] += y2 * 3.0f;
    o[6] += z2 * 3.0f;
    o[4] -= m1x * 2.0f;
    o[5] -= m1y * 2.0f;
    o[6] -= m1z * 2.0f;
    o[4] -= m2x;
    o[5] -= m2y;
    o[6] -= m2z;
    o[0] = x1;
    o[1] = y1;
    o[2] = z1;
    o[3] = w1;
    o[0] *= 2.0f;
    o[1] *= 2.0f;
    o[2] *= 2.0f;
    o[0] -= x2 * 2.0f;
    o[1] -= y2 * 2.0f;
    o[2] -= z2 * 2.0f;
    o[0] += m1x;
    o[1] += m1y;
    o[2] += m1z;
    o[0] += m2x;
    o[1] += m2y;
    o[2] += m2z;
}

extern "C" void fn_1_C3B54(void* self) {
    char* s = (char*)self;
    // lbl_1_bss_84C0 -> +4 -> +8 is a signed frame timer.
    s32 timer = *(s32*)(*(char**)((char*)lbl_1_bss_84C0 + 4) + 8);
    f32 dt = 0.001f * (f32)timer;

    if (*(void**)(s + 0x70) != 0) {
        if (*(f32*)(s + 0x78) < 1.0f) {
            f32 v = *(f32*)(s + 0x78) + dt * *(f32*)(s + 0x7C);
            if (v >= 1.0f)
                v = 1.0f;
            *(f32*)(s + 0x78) = v;

            f32 out[4];
            fn_1_C40DC(self, out, v);
            *(f32*)(s + 0x10) = out[0];
            *(f32*)(s + 0x14) = out[1];
            *(f32*)(s + 0x18) = out[2];
            *(f32*)(s + 0x40) = *(f32*)(s + 0xC0);
            *(f32*)(s + 0x50) = *(f32*)(s + 0xD0);
            *(f32*)(s + 0x54) = *(f32*)(s + 0xD4);
            *(f32*)(s + 0x58) = *(f32*)(s + 0xD8);
            *(f32*)(s + 0x5C) = *(f32*)(s + 0xDC);

            // Retail passes the bits of out[1] (same word as +0x14) as the 5th argument.
            union {
                f32 f;
                u32 w;
            } yb;
            yb.f = out[1];
            f32 res[4];
            fn_1_C35D8(res, s + 0x40, s + 0xE0, 0, (void*)yb.w, *(f32*)(s + 0x78));
            *(u8*)(s + 0xC) = 1;
        }

        *(f32*)(s + 0x74) = *(f32*)(s + 0x74) - dt;
        if (*(f32*)(s + 0x74) < 0.0f) {
            typedef f32 (*VFn)(void*);
            void* vt = *(void**)(s + 0x4);
            *(f32*)(s + 0x74) = ((VFn)*(void**)((char*)vt + 0x2C))(self);
            if (!(*(f32*)(s + 0x74) <= 0.0f))
                *(u8*)(s + 0x60) = 1;
        }
    }
    fn_1_C2BB8(self);
}
