// cri unit .text 0x801D01F0-0x801D0244: closes the handle at the first word of the struct at self+0x1aec, reporting 0xFF000D0A on failure.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801B1C04(int handle);
int fn_801CFBFC(void* self, unsigned code);
}

extern "C" int fn_801D01F0(void* self) {
    if (fn_801B1C04(FI(FP(self, 0x1aec), 0)) != 0) {
        return fn_801CFBFC(self, 0xFF000D0A);
    }
    return 0;
}
