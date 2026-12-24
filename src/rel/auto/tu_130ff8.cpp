// main_rel unit .text 0x130FF8-0x131050
extern "C" void fn_800A6EE0(void* m, void* v);

struct Vec3 {
    float x, y, z;
    void set(float ax, float ay, float az) {
        x = ax;
        y = ay;
        z = az;
    }
};

struct Self {
    char pad0[0x28];
    Vec3 pos;
    char* node; // +0x34
};

extern "C" void fn_1_130FF8(Self* self, Vec3* v) {
    fn_800A6EE0(self->node + 0x20, v);
    self->pos.set(v->x, v->y, v->z);
}
