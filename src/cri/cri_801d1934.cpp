// cri unit .text 0x801D1934-0x801D1AA0: restores the saved header block and sets the decoder state.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801B738C(void* self, void* range, int* out);
int fn_801CFBFC(void* self, unsigned code);
int fn_801D862C(void* self, int k);
}

extern "C" int fn_801D1934(void* self) {
    int restored = 0;
    char* base = (char*)FP(self, 0x2908);
    char* dec = (char*)FP(self, 0x1b30);
    char* e = 0;
    if (base != 0 && FI(dec, 0x88) <= 0) e = base + 0xac4;

    if (e != 0 && FI(e, 0) != 0) {
        for (int i = 0; i < 10; i++) FI(self, 0xcdc + i * 4) = FI(e, 0xc + i * 4);
        int range[2];
        range[0] = (int)(e + 0x34);
        range[1] = FI(e, 0x234);
        int out;
        if (fn_801B738C(FP(dec, 0), range, &out) != 0) {
            int err = fn_801CFBFC(self, 0xFF000F1B);
            if (err != 0) return err;
        } else {
            restored = 1;
        }
    }
    FI(dec, 0x74) = 2;
    if (restored && fn_801D862C(self, 0x30) != 0) {
        FI(dec, 0x78) = 0xC8;
    } else {
        FI(dec, 0x78) = 0xC0;
    }
    return 0;
}
