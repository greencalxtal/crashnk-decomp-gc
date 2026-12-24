// cri unit .text 0x801D0710-0x801D08B4: classifies the packet at data and decides whether the caller may go on.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801B1918(const unsigned char* p);
int fn_801CD09C(void* self, int idx);
int fn_801CE3C4(void* self);
int fn_801CE36C(void* self);
int fn_801CCEA4(void* self, int idx);
void fn_801CCEB4(void* self, int idx, int v);
}

extern "C" int fn_801D0710(void* self, const unsigned char* data, int size, int mode) {
    char* st = (char*)FP(self, 0x1aec);
    int idx = FI(self, 0x1af4);
    int need = FI(self, 0x28);
    int code = 0;
    if (size >= 4) {
        code = fn_801B1918(data);
        if (code == 0x80000) {
            if (FI(self, 0x1b04) < 0) {
                FI(self, 0x1b04) = fn_801CD09C(self, idx) + 4;
            }
            FI(st, 0x30) = 1;
        } else if (code != 0) {
            FI(st, 0x30) = 0;
        }
    }
    if ((code == 0x80000 && !fn_801CE3C4(self) && !fn_801CE36C(self)) ||
        (mode < 4 && fn_801CCEA4(self, idx) == 1)) {
        fn_801CCEB4(self, FI(self, 0x1afc), 1);
        fn_801CCEB4(self, FI(self, 0x1af8), 1);
        fn_801CCEB4(self, FI(self, 0x1b00), 1);
        return 0;
    }
    if (size < need && code == 0x10000) {
        return 0;
    }
    return 1;
}
