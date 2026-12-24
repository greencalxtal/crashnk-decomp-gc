// cri unit .text 0x801DAA4C-0x801DAB08: fn_801DAA4C (forward to fn_801CCEE4), fn_801DAA74 (query into out)

#define CRI_AT(T, p, off) (*(T*)((unsigned char*)(p) + (off)))

extern "C" {
int fn_801CCEE4(void* self, int a, int b);
int fn_801CCF48(void* self, int a, int* out);
int fn_801D8DE0(void* self, int a);

int fn_801DAA4C(void* self, int arg) {
    return fn_801CCEE4(self, CRI_AT(int, self, 0x1c48), arg);
}

int fn_801DAA74(void* self, int* out) {
    int t = CRI_AT(int, self, 0x48);
    if ((unsigned)(t - 3) > 1u) {
        out[0] = 0;
        return 0;
    }
    int r = fn_801CCF48(self, CRI_AT(int, self, 0x1c48), out);
    if (r != 0) return r;
    if (fn_801D8DE0(self, out[0]) == 0) out[0] = 0;
    return 0;
}

}
