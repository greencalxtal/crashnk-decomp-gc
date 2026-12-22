// REL unit .text 0x1B864..0x1B8B0: camera getter for three vectors.
// Names are local placeholders: only offsets are verified from retail.

struct Vec3 {
    float x, y, z;
};

// Retail copies each float in order (load, store).
#pragma scheduling off
static inline void copy3(float* out, const float* in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

extern "C" void fn_1_1B864(const float* self, float* a, float* b, float* c) {
    copy3(b, self + 0x2C0 / 4);
    copy3(a, self + 0x2CC / 4);
    copy3(c, self + 0x2D8 / 4);
}
