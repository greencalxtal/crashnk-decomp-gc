// cri unit .text 0x801CE130-0x801CE294
// 32-entry queue of (sample count, rate) on the CRI object at self+0xCC0.

#define FI(p, off) (*(int*)((char*)(p) + (off)))

extern "C" {
void fn_801CFAE4(int* lk);
void fn_801CFAC4(int* lk);
}

extern "C" int fn_801CE130(void* self, int* value, int* rate) {
    char* e = (char*)self + 0xCC0;
    int lk;
    int ret;
    fn_801CFAE4(&lk);
    if (FI(e, 0x1B0) - FI(e, 0x1B4) <= 0) {
        *value = -1;
        ret = 0;
    } else {
        ret = 1;
        *rate = FI(e, 0x1A8);
        *value = FI(e, 0x1B8 + FI(e, 0x1B4) % 32 * 4);
        FI(e, 0x1B4)++;
    }
    fn_801CFAC4(&lk);
    return ret;
}

extern "C" int fn_801CE1EC(void* self, int value, int rate) {
    char* e = (char*)self + 0xCC0;
    int lk;
    int ret;
    fn_801CFAE4(&lk);
    if (FI(e, 0x1B0) - FI(e, 0x1B4) >= 32) {
        ret = 0;
    } else {
        FI(e, 0x1A8) = rate;
        ret = 1;
        FI(e, 0x1B8 + FI(e, 0x1B0) % 32 * 4) = value;
        FI(e, 0x1B0)++;
    }
    fn_801CFAC4(&lk);
    return ret;
}
