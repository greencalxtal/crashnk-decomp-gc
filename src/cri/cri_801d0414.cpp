// cri unit .text 0x801D0414-0x801D0710: refreshes the summary in the struct at self+0x1aec and applies slot flags.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
void fn_801B1AE0(int h, int* out, int k);
void fn_801B1B8C(int h, int* out);
int fn_801CCEC4(void* self, int idx);
void fn_801CCED4(void* self, int idx, int v);
int fn_801CD008(void* self, int idx);
int fn_801D862C(void* self, int k);
void fn_801D86CC(void* self, int k, int v);
int fn_801DA0E0(void* self, int k);
}

extern "C" void fn_801D0414(void* self) {
    int r28 = 0;
    int r30 = 0;
    int h0 = FI(FP(self, 0x1aec), 0);
    char* st = (char*)FP(self, 0x1aec);
    for (int r29 = 0; r29 < 3; r29++) {
        int b34[8]; // fn_801B1AE0 writes 8 words
        fn_801B1AE0(h0, b34, r29);
        int m = b34[2];
        if (r28 > m) m = r28;
        r28 = m;
        m = b34[3];
        if (r30 > m) m = r30;
        r30 = m;
    }
    FI(st, 0x8) = r28;
    FI(st, 0x4) = r30;

    int r29 = fn_801CCEC4(self, FI(self, 0x1afc));
    int r30b = fn_801CCEC4(self, FI(self, 0x1af8));
    if ((fn_801CCEC4(self, FI(self, 0x1b00)) | (r29 | r30b)) != 1 &&
        fn_801CCEC4(self, FI(self, 0x1af4)) == 1) {
        int n = FI(self, 0x8);
        int lim = FI(self, 0x9f8);
        if (n <= 0) {
            char* q = (char*)self + FI(self, 0x1af4) * 0x74;
            n = FI(q, 0x115c);
        }
        if (n <= 0) {
            n = lim;
        }
        if (n < lim) {
            lim = n;
        }
        if (fn_801CD008(self, 0) >= lim) {
            fn_801CCED4(self, FI(self, 0x1afc), 1);
            fn_801CCED4(self, FI(self, 0x1af8), 1);
            fn_801CCED4(self, FI(self, 0x1b00), 1);
        }
    }

    int b8[4];
    fn_801B1B8C(h0, b8);
    if (b8[2] != -1 && b8[2] > 0) {
        FI(self, 0x924) = b8[2];
    }
    int b14[8];
    fn_801B1AE0(h0, b14, 1);
    if (b14[4] != -1) {
        FI(self, 0x928) = b14[4];
    }
    if (FI(self, 0x930) == -1) {
        FI(self, 0x930) = FI(st, 0x8);
    }
    if (FI(self, 0x934) == -1) {
        FI(self, 0x934) = FI(st, 0x4);
    }
    if (fn_801D862C(self, 6) == 1 && FI(st, 0x8) == 0 && fn_801DA0E0(self, 6) != 0) {
        fn_801D86CC(self, 6, 0);
    }
    if (fn_801D862C(self, 5) == 1 && FI(st, 0x4) == 0 && fn_801DA0E0(self, 7) != 0) {
        fn_801D86CC(self, 5, 0);
    }

    unsigned base = FI(self, 0x2908);
    char* e;
    if (base == 0) {
        e = 0;
    } else if (FI(st, 0x14) > 0) {
        e = 0;
    } else {
        e = (char*)base + 0x8a0;
    }
    if (e != 0) {
        int t = FI(st, 0x10);
        if (t != 0x7FFFFFFF) {
            FI(self, 0xdd8) = t - FI(e, 0x18);
            if (FI(e, 0) == 0) {
                FI(e, 0x4) = FI(self, 0x924) * 0x32;
                FI(e, 0x8) = FI(self, 0x928);
                FI(e, 0xc) = FI(st, 0x4);
                FI(e, 0x10) = FI(st, 0x8);
                FI(e, 0x14) = FI(self, 0xdd4);
                FI(e, 0x18) = FI(st, 0xc);
                FI(e, 0x1c) = FI(st, 0x20);
                FI(e, 0x20) = FI(st, 0x24);
            }
        }
    }
}
