// REL unit .text 0x15280..0x15504: applies the camera's offset to a matrix.
// The source at self+0xC returns a float per channel (vtable slot 0x30); each
// value is the difference of a channel pair. The result is a translation along
// Z (scaled by params+8) followed by rotations about Y, Z and X (degrees).
// Names are local placeholders: only offsets and call targets are verified.

typedef float f32;

struct Source {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual f32 get(int channel);  // 0x30
};

struct Params {
    void* pad0;
    void* pad4;
    f32 scale;  // 0x08
};

struct Camera {
    void* pool;      // 0x00
    void* vtbl;      // 0x04
    void* f8;        // 0x08
    Source* source;  // 0x0C
    Params* params;  // 0x10
};

struct V3 {
    f32 x, y, z;
};

extern "C" {
extern const f32 lbl_1_rodata_13E18;  // -1.0f
extern const f32 lbl_1_rodata_13E1C;  // 0.0f
extern const f32 lbl_1_rodata_13E20;  // 1.0f
extern const f32 lbl_1_rodata_13E24;  // pi / 180
void fn_800A6FB8(void* m, V3* v);
void fn_800A764C(void* m, V3* axis, f32 angle);
}

static inline V3 vec(f32 x, f32 y, f32 z) {
    V3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

extern "C" void fn_1_15280(Camera* self, void* m) {
    if (self->source != 0) {
        f32 a = self->source->get(0x11);
        f32 dist = lbl_1_rodata_13E18 * self->source->get(0x12) + a;
        f32 b = self->source->get(0x14);
        f32 yaw = lbl_1_rodata_13E18 * self->source->get(0x13) + b;
        f32 c = self->source->get(0x16);
        f32 roll = lbl_1_rodata_13E18 * self->source->get(0x15) + c;
        f32 d = self->source->get(0x18);
        f32 e = self->source->get(0x17);
        f32 z = dist * self->params->scale;
        f32 pitch = lbl_1_rodata_13E18 * e + d;

        V3 t = vec(lbl_1_rodata_13E1C, lbl_1_rodata_13E1C, z);
        fn_800A6FB8(m, &t);
        V3 ay = vec(lbl_1_rodata_13E1C, lbl_1_rodata_13E20, lbl_1_rodata_13E1C);
        fn_800A764C(m, &ay, lbl_1_rodata_13E24 * yaw);
        V3 az = vec(lbl_1_rodata_13E1C, lbl_1_rodata_13E1C, lbl_1_rodata_13E20);
        fn_800A764C(m, &az, lbl_1_rodata_13E24 * roll);
        V3 ax = vec(lbl_1_rodata_13E20, lbl_1_rodata_13E1C, lbl_1_rodata_13E1C);
        fn_800A764C(m, &ax, lbl_1_rodata_13E24 * pitch);
    }
}
