// REL unit .text 0x1D8A30..0x1D8A74 (head of auto/tu_1d80b0): copies a Vec3
// into a local array and forwards it to fn_1_1D8A74 with count 1.

extern "C" {
void fn_1_1D8A74(void* self, float* v, int count, int arg);

void fn_1_1D8A30(void* self, float* v, int arg) {
    float tmp[3];
    tmp[0] = v[0];
    tmp[1] = v[1];
    tmp[2] = v[2];
    fn_1_1D8A74(self, tmp, 1, arg);
}
}
