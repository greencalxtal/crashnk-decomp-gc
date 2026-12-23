// main_rel unit .text 0x290968-0x2909D8
// Velocity of the body at world point p: out = vel + ang x (p - pos).

struct Hk787Motion {
    void* vt;               // 0x000
    unsigned char pad04[0x2C];
    float pos[3];           // 0x030
    unsigned char pad3c[0x04];
    float quat[4];          // 0x040
    unsigned char pad50[0x10];
    float vel[3];           // 0x060
    unsigned char pad6c[0x04];
    float ang[3];           // 0x070
};

extern "C" void fn_1_290968(float* out, const Hk787Motion* self, const float* p) {
    float dx = p[0] - self->pos[0];
    float dy = p[1] - self->pos[1];
    float dz = p[2] - self->pos[2];
    float wx = self->ang[0];
    float wy = self->ang[1];
    float wz = self->ang[2];
    out[0] = self->vel[0] + (wy * dz - wz * dy);
    out[1] = self->vel[1] + (wz * dx - wx * dz);
    out[2] = self->vel[2] + (wx * dy - wy * dx);
}
