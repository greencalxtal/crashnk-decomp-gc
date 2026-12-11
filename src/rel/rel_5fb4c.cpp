// REL unit .text 0x5FB4C..0x5FDA8 (hot census function, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): feeds the clamped speed
// factor to the eight HUD slots, enabling the slot that matches the current
// speed class (scene->0x2C) when the widget is in state 1. Offsets, calls and
// arguments from the retail disassembly (tu_05d6c8.s).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
void fn_1_106270(void*, s32, f32, s32, s32);
}

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }

static s32 is(void* self, s32 cls, s32 id) {
    return *(s32*)B(self, 0xCDC) == 1 && cls == id;
}

extern "C" void fn_1_5FB4C(void* self, s32 unused, s32 b, s32 c) {
    void* scene = *(void**)B(self, 8);
    f32 x = *(f32*)B(scene, 0x6C) / 24.0f;
    if (x >= 1.0f) x = 1.0f;
    f32 t = 0.0f;
    if (x > 0.0f) {
        t = *(f32*)B(scene, 0x6C) / 24.0f;
        if (t >= 1.0f) t = 1.0f;
    }
    s32 cls = 0;
    if (*(s32*)B(self, 0x8B0) != -1 && 0.1f < t) cls = *(s32*)B(scene, 0x2C);

    fn_1_106270(B(self, 0xA88), is(self, cls, 0xF), t, b, c);
    fn_1_106270(B(self, 0xAAC), is(self, cls, 0x10), t, b, c);
    fn_1_106270(B(self, 0xAD0), is(self, cls, 0x11), t, b, c);
    fn_1_106270(B(self, 0xAF4), is(self, cls, 0x14) || is(self, cls, 0x12), t, b, c);
    fn_1_106270(B(self, 0xB18), is(self, cls, 0x13), t, b, c);
    fn_1_106270(B(self, 0xB3C), is(self, cls, 0x15), t, b, c);
    fn_1_106270(B(self, 0xB60), is(self, cls, 0x16), t, b, c);
    fn_1_106270(B(self, 0xB84), is(self, cls, 0x5), t, b, c);
}
