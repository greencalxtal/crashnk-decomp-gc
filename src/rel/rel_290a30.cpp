// main_rel unit .text 0x290A30-0x290B40
// Calls fn_1_28EFA0 on every element with the negated vector, then adds the
// input to the accumulator at +0x2A0 and runs the fn_1_2913B0 / fn_1_29117C
// pair on the two stack outputs.

struct Hk787Motion {
    void* vt;               // 0x000
    unsigned char pad04[0x288 - 0x04];
    int cap288;             // 0x288
    int count;              // 0x28C
    void** items;           // 0x290
    int counter;            // 0x294
    unsigned char pad298[0x08];
    float acc[3];           // 0x2A0
};

extern "C" {
void fn_1_28EFA0(void* elem, float* v);
void fn_1_2913B0(void* obj, float* out3, float* outMat);
void fn_1_29117C(void* obj, const float* out3, const float* outMat);
}

extern "C" void fn_1_290A30(Hk787Motion* self, const float* v) {
    int n = self->count;
    for (int i = 0; i < n; i++) {
        float neg[3] = {-v[0], -v[1], -v[2]};
        fn_1_28EFA0(self->items[i], neg);
    }
    float out3[4];  // fn_1_2913B0 stores four lanes (outA[3] = 0.0f)
    float outMat[12];
    fn_1_2913B0(self, out3, outMat);
    self->acc[0] += v[0];
    self->acc[1] += v[1];
    self->acc[2] += v[2];
    fn_1_29117C(self, out3, outMat);
}
