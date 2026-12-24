// cri unit .text 0x801DA860-0x801DA970: fn_801DA860 (three-entry table init), fn_801DA8D8 (two gated calls)

#define CRI_AT(T, p, off) (*(T*)((unsigned char*)(p) + (off)))

extern "C" {
void fn_801CD810(void* self, int idx, int slot, int* in);
int fn_801CCEA4(void* self, int code);
int fn_801CCEC4(void* self, int code);
int fn_801DA0C0(void* self, int code);
void fn_801DA0D0(void* self, int code, int v);
int fn_801DA0E0(void* self, int code);
void fn_801DA0F0(void* self, int code, int v);

int fn_801DA860(void* self) {
    unsigned char* base = (unsigned char*)self + 0x28d4;
    CRI_AT(unsigned char*, self, 0x1cc8) = base;
    int idx = CRI_AT(int, self, 0x1cd0);
    CRI_AT(int, self, 0x28d4) = 0;
    for (int i = 0; i < 3; i++) {
        int* rec = (int*)(base + 0x10 * i);
        rec[1] = 0;
        rec[2] = 0;
        rec[3] = 0;
        rec[4] = 0;
        fn_801CD810(self, idx, i, &rec[1]);
    }
    return 0;
}

int fn_801DA8D8(void* self) {
    if (fn_801DA0C0(self, 8) != 1) {
        if (fn_801CCEA4(self, CRI_AT(int, self, 0x1cd0)) == 1) fn_801DA0D0(self, 8, 1);
    }
    if (fn_801DA0E0(self, 8) != 1) {
        if (fn_801CCEC4(self, CRI_AT(int, self, 0x1cd0)) == 1) fn_801DA0F0(self, 8, 1);
    }
    return 0;
}

}
