// cri unit .text 0x801DFB48-0x801DFE60: mwPlyFxCnvFrmYUV422 and fn_801DFBF4,
// which packs the frame descriptor (0x80-byte block) from the source record
// and the player's mode words. Mode words outside their range report through
// fn_801DF184 and fall back to a default.

#define I32AT(base, off) (*(int*)((char*)(base) + (off)))
#define PTRAT(base, off) (*(void**)((char*)(base) + (off)))

extern const char lbl_801EC810[];
extern const char lbl_801ECE68[];
extern const char lbl_801ECE9C[];

extern "C" {
void fn_801DF184(const char* fmt, ...);
int fn_801E3D28(void* self);
void fn_801DE724(int a, int b, int c, int* out);
void fn_801AED38(void* p, int* a, int* b);
void fn_801AF338(void* p, void* blk, int c);
}

// v when lo <= v <= hi; otherwise reports err and returns dflt
static int in_range(int v, int lo, int hi, const char* err, int dflt) {
    if (v >= lo && v <= hi) {
        return v;
    }
    fn_801DF184(err);
    return dflt;
}

extern "C" void fn_801DFBF4(void* self, void* src, void* out) {
    int mode = I32AT(src, 4);
    I32AT(out, 0) = in_range(mode, 1, 3, lbl_801EC810 + 0x790, 3);
    int s8 = I32AT(src, 8);
    int sc = I32AT(src, 0xc);
    I32AT(out, 0x44) = s8;
    I32AT(out, 0x48) = sc;
    if (mode == 3) {
        int t[6];
        fn_801DE724(I32AT(src, 0), s8, sc, t);
        I32AT(out, 4) = t[0];
        I32AT(out, 8) = t[3];
        I32AT(out, 0xc) = sc;
        I32AT(out, 0x14) = t[1];
        I32AT(out, 0x18) = t[4];
        I32AT(out, 0x1c) = sc;
        I32AT(out, 0x24) = t[2];
        I32AT(out, 0x28) = t[5];
        I32AT(out, 0x2c) = sc;
    } else {
        I32AT(out, 4) = I32AT(src, 0);
        I32AT(out, 8) = s8;
        I32AT(out, 0xc) = sc;
    }
    I32AT(out, 0x4c) = I32AT(src, 0x30);
    int l8, lc;
    fn_801AED38(PTRAT(self, 0xa8), &l8, &lc);
    I32AT(out, 0x50) = l8;
    I32AT(out, 0x54) = lc;
    I32AT(out, 0x58) = 0;
    I32AT(out, 0x5c) = 0;
    I32AT(out, 0x60) = in_range(I32AT(self, 0x88), 1, 3, lbl_801EC810 + 0x768, 3);
    I32AT(out, 0x64) = in_range(I32AT(self, 0x8c), 1, 3, lbl_801EC810 + 0x744, 1);
    I32AT(out, 0x68) = I32AT(self, 0x90);
    I32AT(out, 0x6c) = I32AT(self, 0x94);
    I32AT(out, 0x70) = I32AT(self, 0x98);
    I32AT(out, 0x74) = in_range(I32AT(self, 0x9c), 0, 1, lbl_801EC810 + 0x724, 1);
    I32AT(out, 0x78) = in_range(I32AT(self, 0xa0), 0, 1, lbl_801EC810 + 0x724, 1);
}

extern "C" void mwPlyFxCnvFrmYUV422(void* self, void* src, int c) {
    if (fn_801E3D28(self) == 0) {
        fn_801DF184(lbl_801ECE68);
        return;
    }
    if (I32AT(src, 0) == 0) {
        fn_801DF184(lbl_801ECE9C);
        return;
    }
    void* o = PTRAT(self, 0xa8);
    char blk[0x80];
    fn_801DFBF4(self, src, blk);
    fn_801AF338(o, blk, c);
}
