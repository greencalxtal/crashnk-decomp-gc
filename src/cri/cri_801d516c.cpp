// CRI unit, DOL .text 0x801D516C..0x801D547C: fn_801D516C, the per-tick step of
// one handle: pumps fn_801D4A20 / fn_801D3E38 until no progress, then advances
// the handle state. self+0x1b30 is the per-stream work block.

#define FW(p, o) (*(int*)((char*)(p) + (o)))
#define FP(p, o) (*(void**)((char*)(p) + (o)))

extern "C" {
int fn_801B5C74(void* h, int* out);
int fn_801B7C58(void* h, int idx, int val);
int fn_801CCEA4(void* self, int code);
void fn_801CCEB4(void* self, int code, int v);
int fn_801CCEC4(void* self, int code);
void fn_801CCED4(void* self, int code, int v);
int fn_801CD008(void* self, int idx);
int fn_801CD0AC(void* self, int idx);
int fn_801CF074(void* self);
int fn_801CFB04(void* self);
int fn_801CFBFC(void* self, unsigned code);
int fn_801D3E38(void* self, int arg4, unsigned flags, int* out);
int fn_801D4A20(void* self, int* out1, int* out2);
int fn_801D5CF8(void* self);
int fn_801D5D94(void* self);
int fn_801D862C(void* self, int k);
void fn_801D86CC(void* self, int k, int v);
int fn_801DA0A4(void* self, int k);
}

static int input_done(void* self) {
    void* wk = FP(self, 0x1b30);
    int idx = FW(self, 0x1b38);
    void* h = FP(wk, 0);
    if (fn_801CCEA4(self, idx) == 1) return 1;
    if (FW(self, 0x78) != 0 && FW(self, 0xf4) == 0) return 1;
    int t;
    fn_801B5C74(h, &t);
    if (t == 0x3ffff) return 1;
    if (fn_801CD008(self, 1) >= FW(wk, 0xe4)) return 1;
    int k = !fn_801DA0A4(self, 1);
    int max = fn_801CD0AC(self, k);
    if (fn_801CD008(self, k) >= max) return 1;
    return 0;
}

static int ready_to_start(void* self) {
    if (fn_801D5D94(self)) return 1;
    int lim = FW(self, 0x9fc);
    int cap = FW(self, 0x2c);
    if (lim == -1) lim = cap;
    if (cap < lim) lim = cap;
    if (fn_801D5CF8(self) >= lim && input_done(self)) return 1;
    return 0;
}

extern "C" int fn_801D516C(void* self) {
    if (fn_801D862C(self, 5) == 0) return 0;
    if (fn_801CCEA4(self, FW(self, 0x1b3c)) == 1) return 0;

    if (fn_801D862C(self, 0x1c) != 0 && fn_801CF074(self) != -1) {
        void* h = 0;
        int bad = 0;
        if (self != 0) {
            if (fn_801CFB04(self) != 0) {
                fn_801CFBFC(0, 0xff000181);
                bad = 1;
            } else {
                h = FP(FP(self, 0x1b30), 0);
            }
        }
        if (!bad && fn_801B7C58(h, 5, 0) != 0) fn_801CFBFC(self, 0xff000f12);
    }

    int err, more;
    do {
        int a, b;
        err = fn_801D4A20(self, &a, &b);
        if (err != 0) break;
        err = fn_801D3E38(self, a, (unsigned)b, &more);
        if (err != 0) break;
    } while (more != 0);

    int idx2 = FW(self, 0x1b3c);
    int idx1 = FW(self, 0x1b38);
    if (fn_801CCEC4(self, idx2) != 1 && fn_801CCEC4(self, idx1) == 1 && ready_to_start(self)) {
        fn_801CCED4(self, idx2, 1);
        if (FW(self, 0xdc4) != 0x7fffffff) FW(self, 0xda4) = 1;
    }

    int count = fn_801D5CF8(self);
    if (count == -1 || (fn_801D5D94(self) != 0 && count == 1 && FW(self, 0x960) != 0)) {
        fn_801CCEB4(self, FW(self, 0x1b3c), 1);
        if (FW(self, 0x94c) == 0) fn_801D86CC(self, 5, 0);
    }
    return err;
}
