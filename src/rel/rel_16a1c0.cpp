// REL unit .text 0x16A1C0..0x16A208: is the client within the radius at
// self+0x18 of the point at self+0x0C?

extern "C" {
float fn_1_17176C(void* client, float* pos);

bool fn_1_16A1C0(char* self, void* client) {
    float d = fn_1_17176C(client, (float*)(self + 0x0C));
    float r = *(float*)(self + 0x18);
    return d < r * r;
}
}
