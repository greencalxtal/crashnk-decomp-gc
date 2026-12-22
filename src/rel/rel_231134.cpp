// REL unit .text 0x231134..0x2311D8 (inside auto/tu_230be4): clamps the
// argument to the self->0x5C maximum, scales it by self->0x58 with a 0.95
// bias, clamps the result to [1, self->0x60] and forwards it to
// fn_1_2AC15C on self->0x64->8.

extern "C" {
extern float lbl_1_rodata_17A50;
extern float lbl_1_rodata_17A78;
void fn_1_2AC15C(void*, int, float);

void fn_1_231134(char* self, float f) {
    char* owner = *(char**)(self + 0x64);
    if (owner == 0)
        return;
    if (f <= lbl_1_rodata_17A50)
        return;
    float max = *(float*)(self + 0x5C);
    if (f >= max)
        f = max;
    int n = (int)(f * *(float*)(self + 0x58) + lbl_1_rodata_17A78);
    int cap = *(int*)(self + 0x60);
    int value = n < cap ? n : cap;
    if (value <= 1)
        value = 1;
    fn_1_2AC15C(*(void**)(owner + 8), value, f);
}
}
