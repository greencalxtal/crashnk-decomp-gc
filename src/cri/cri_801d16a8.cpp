// cri unit .text 0x801D16A8-0x801D17D8: drains the input ring of slot self+0x1af4 through the demuxer.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801CCEA4(void* self, int idx);
int fn_801CD504(void* self, int idx, int* out);
int fn_801D138C(void* self, unsigned char* data, int size, int* used, int mode);
int fn_801CD17C(void* self, int idx, int size);
void fn_801D0414(void* self);
}

extern "C" int fn_801D16A8(void* self) {
    int a = fn_801CCEA4(self, FI(self, 0x1afc));
    int b = fn_801CCEA4(self, FI(self, 0x1af8));
    int c = fn_801CCEA4(self, FI(self, 0x1b00));
    if ((c & (a & b)) == 1) return 0;

    int ret = 0;
    int total = 0;
    while (total < 0x7FFFFFFF) {
        int r[7];
        ret = fn_801CD504(self, FI(self, 0x1af4), r);
        if (ret != 0) break;
        int used;
        ret = fn_801D138C(self, (unsigned char*)r[0], r[1], &used, r[1] + r[3]);
        if (ret != 0 || used == 0) break;
        ret = fn_801CD17C(self, FI(self, 0x1af4), used);
        if (ret != 0) break;
        total += used;
    }
    if (FI(self, 0x48) == 2) fn_801D0414(self);
    return ret;
}
