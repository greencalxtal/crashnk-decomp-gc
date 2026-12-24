// cri unit .text 0x801D0264-0x801D0414: initialises the state block at self+0x1d04 and opens its handle.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801B1C9C(void);
int fn_801B1E1C(int h, void (*cb)(void), void* self);
int fn_801B1C04(int handle);
int fn_801CFBFC(void* self, unsigned code);
void fn_801D0244(void);
}

extern "C" int fn_801D0264(void* self) {
    char* T = (char*)self + 0x1d04;
    FP(self, 0x1aec) = T;
    FI(self, 0x1d04) = 0;
    FI(self, 0x1d08) = 0;
    FI(self, 0x1d0c) = 0;
    FI(self, 0x1d10) = 0x7FFFFFFF;
    FI(self, 0x1d14) = 0x7FFFFFFF;
    FI(self, 0x1d18) = 0;
    FI(self, 0x1d1c) = 0x7FFFFFFF;
    FI(self, 0x1d20) = 0x7FFFFFFF;
    FI(self, 0x1d24) = -1;
    FI(self, 0x1d28) = -1;
    FI(self, 0x1d2c) = -1;
    FI(self, 0x1d30) = -1;
    FI(self, 0x1d34) = 0;
    {
        char* B = T + 0x0;
        FI(B, 0x34) = 0;
        FI(B, 0x38) = 0;
        FI(B, 0x3C) = 0;
        FI(B, 0x40) = 0;
        FI(B, 0x44) = 0;
        FI(B, 0x48) = 0;
        FI(B, 0x4C) = 0;
        FI(B, 0x50) = 0;
        FI(B, 0x54) = 0;
        FI(B, 0x58) = 0;
        FI(B, 0x5C) = 0;
        FI(B, 0x60) = 0;
        FI(B, 0x64) = 0;
        FI(B, 0x68) = 0;
        FI(B, 0x6C) = 0;
        FI(B, 0x70) = 0;
        FI(B, 0x74) = 0;
        FI(B, 0x78) = 0;
        FI(B, 0x7C) = 0;
        FI(B, 0x80) = 0;
        FI(B, 0x84) = 0;
        FI(B, 0x88) = 0;
        FI(B, 0x8C) = 0;
        FI(B, 0x90) = 0;
        FI(B, 0x94) = 0;
        FI(B, 0x98) = 0;
        FI(B, 0x9C) = 0;
        FI(B, 0xA0) = 0;
        FI(B, 0xA4) = 0;
        FI(B, 0xA8) = 0;
        FI(B, 0xAC) = 0;
        FI(B, 0xB0) = 0;
    }
    {
        char* B = T + 0x80;
        FI(B, 0x34) = 0;
        FI(B, 0x38) = 0;
        FI(B, 0x3C) = 0;
        FI(B, 0x40) = 0;
        FI(B, 0x44) = 0;
        FI(B, 0x48) = 0;
        FI(B, 0x4C) = 0;
        FI(B, 0x50) = 0;
        FI(B, 0x54) = 0;
        FI(B, 0x58) = 0;
        FI(B, 0x5C) = 0;
        FI(B, 0x60) = 0;
        FI(B, 0x64) = 0;
        FI(B, 0x68) = 0;
        FI(B, 0x6C) = 0;
        FI(B, 0x70) = 0;
        FI(B, 0x74) = 0;
        FI(B, 0x78) = 0;
        FI(B, 0x7C) = 0;
        FI(B, 0x80) = 0;
        FI(B, 0x84) = 0;
        FI(B, 0x88) = 0;
        FI(B, 0x8C) = 0;
        FI(B, 0x90) = 0;
        FI(B, 0x94) = 0;
        FI(B, 0x98) = 0;
        FI(B, 0x9C) = 0;
        FI(B, 0xA0) = 0;
        FI(B, 0xA4) = 0;
        FI(B, 0xA8) = 0;
        FI(B, 0xAC) = 0;
        FI(B, 0xB0) = 0;
    }
    {
        char* B = T + 0x100;
        FI(B, 0x34) = 0;
        FI(B, 0x38) = 0;
        FI(B, 0x3C) = 0;
        FI(B, 0x40) = 0;
    }
    FI(T, 0x144) = 0;
    FI(T, 0x148) = 0;

    int h = fn_801B1C9C();
    if (h == 0) {
        return fn_801CFBFC(self, 0xFF000D08);
    }
    if (fn_801B1E1C(h, fn_801D0244, self) != 0) {
        fn_801B1C04(h);
        return fn_801CFBFC(self, 0xFF000D09);
    }
    FI(T, 0) = h;
    return 0;
}
