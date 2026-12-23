// main_rel unit .text 0x2909D8-0x290A30
// Scales the linear (+0x60) and angular (+0x70) velocities by (1 - t).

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

extern "C" {
extern const float lbl_1_rodata_1B070;  // 1.0f
}

extern "C" void fn_1_2909D8(Hk787Motion* self, float t) {
    float s = lbl_1_rodata_1B070 - t;
    for (int i = 0; i < 3; i++) {
        self->vel[i] *= s;
        self->ang[i] *= s;
    }
}
