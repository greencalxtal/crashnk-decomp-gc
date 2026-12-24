// cri unit .text 0x801D181C-0x801D18A8: one-time init of the demuxer handle pool.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801CFBFC(void* self, unsigned code);
int fn_801B2040(int n, void* buf);
extern int lbl_80280E60[];
extern char lbl_80280E64[];
}

extern "C" int fn_801D181C(void) {
    // compile-time work area size check (0x168 <= 0x200): never fails in this build
    if (fn_801B2040(0x20, lbl_80280E64) != 0) {
        return fn_801CFBFC(0, 0xFF000D01);
    }
    lbl_80280E60[0] = 0;
    return 0;
}
