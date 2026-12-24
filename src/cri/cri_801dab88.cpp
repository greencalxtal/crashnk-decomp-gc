// cri unit .text 0x801DAB88-0x801DAC7C: gated state update, returns 0 on every path

#define CRI_AT(T, p, off) (*(T*)((unsigned char*)(p) + (off)))

extern "C" {
int fn_801D862C(void* self, int code);
int fn_801D89AC(void* self);
int fn_801DA0C0(void* self, int code);
int fn_801CCEA4(void* self, int code);
void fn_801DA0D0(void* self, int code, int v);
int fn_801DA0E0(void* self, int code);
int fn_801CCEC4(void* self, int code);
void fn_801DA0F0(void* self, int code, int v);

int fn_801DAB88(void* self) {
    if (fn_801D862C(self, 5) == 0) return 0;

    if (fn_801DA0C0(self, 6) != 1 && fn_801CCEA4(self, CRI_AT(int, self, 0x1c48)) == 1) {
        int cond;
        if (fn_801D862C(self, 0xf) == 0) {
            cond = 1;
        } else {
            cond = (fn_801D89AC(self) != 0);
        }
        if (cond) fn_801DA0D0(self, 6, 1);
    }

    if (fn_801DA0E0(self, 6) != 1 && fn_801CCEC4(self, CRI_AT(int, self, 0x1c48)) == 1) {
        fn_801DA0F0(self, 6, 1);
    }
    return 0;
}

}
