// CRI unit, DOL .text 0x801D5C70..0x801D6EDC: frame slot search, player
// control calls, player reset / destroy / create.
// lbl_80280C3C is the global player block: a 0x190-byte default record,
// a busy flag at +0x1FC and the table of 8 live players at +0x204.

#define FI(p, o) (*(int*)((char*)(p) + (o)))
#define FP(p, o) (*(void**)((char*)(p) + (o)))

// Creation parameters; copied to the head of the player record.
struct Cfg {
    int w[17];
};

extern "C" {
extern char lbl_80280C3C[];
void fn_801B0964(void* dst, const void* src, int n);
int fn_801CD844(void* self, int* cfg);
void fn_801CD9FC(void* self);
int fn_801CDAC8(void* self, void* rec, int* cfg);
void fn_801CCEB4(void* self, int code, int v);
void fn_801CFA48(void* p);
void fn_801CFA5C(void* p);
void fn_801CFAC4(int* lk);
void fn_801CFAE4(int* lk);
void fn_801CFCD8(void* p);
int fn_801CFB04(void* self);
int fn_801CFBFC(void* self, unsigned code);
int fn_801D862C(void* self, int k);
void fn_801D86CC(void* self, int k, int v);
void fn_801D84F0(void* p);
void fn_801D8EE0(void* self, int k);
void fn_801D9D6C(void* self, void* rec);
int fn_801DA100(void* self, int a, int b, int c, int d);
int fn_801DA154(void* self, int k);
int fn_801DA52C(void* self, void* rec, int* cfg, int arg);
void fn_801DAD20(void* p);
void fn_801DE318(void* dst, int val, int words);
void* fn_801D6B80(int* cfg, int arg);

void* fn_801D5C70(void* self) {
    int lk;
    fn_801CFAE4(&lk);
    char* wk = (char*)FP(self, 0x1b30);
    int n = FI(wk, 0x134);
    char* s = wk + 0x138;
    int i;
    for (i = 0; i < n; i++, s += 0x78) {
        if (FI(s, 0) == 0) {
            FI(s, 0) = 1;
            break;
        }
    }
    if (i == n) s = 0;
    fn_801CFAC4(&lk);
    return s;
}

int fn_801D5CF8(void* self) {
    int lk;
    fn_801CFAE4(&lk);
    char* wk = (char*)FP(self, 0x1b30);
    int count = 0;
    char* s = wk + 0x138;
    for (int i = 0; i < FI(wk, 0x134); i++, s += 0x78) {
        if (FI(s, 0) == 2 || FI(s, 0) == 4) count++;
    }
    if (FI(wk, 0x7c) == 1 && count == 0) count = -1;
    fn_801CFAC4(&lk);
    return count;
}

void fn_801D5D88(void* self, int v) {
    FI(FP(self, 0x1b30), 0x80) = v;
}

int fn_801D5D94(void* self) {
    return FI(FP(self, 0x1b30), 0x7c);
}

void fn_801D5DA0(void* self) {
    FI(FP(self, 0x1b30), 0x7c) = 1;
}

int fn_801D5DB0(void* self, int v) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000145);
    fn_801D86CC(self, 0x1e, v);
    return 0;
}

#pragma dont_inline on
int fn_801D5E18(void* self) {
    FI(self, 0x4c) = 3;
    return 0;
}
#pragma dont_inline reset

int fn_801D5E28(void* self) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000143);
    FI(self, 0x4c) = 3;
    return 0;
}
}

static inline int send_pause(void* self, int k) {
    if (FI(self, 0x4c) != 3 && FI(self, 0x4c) != 4) return 0;
    fn_801D8EE0(self, k);
    int r = fn_801DA100(self, 7, 8, k, 0);
    if (r != 0) return r;
    return 0;
}

static inline int pause_step(void* self, int mode) {
    int r = 0;
    switch (mode) {
    case 2:
        if (FI(self, 0x48) == 4) r = send_pause(self, 2);
        break;
    case 1:
        if (FI(self, 0x54)++ == 0) r = send_pause(self, 1);
        break;
    case 0:
        if (--FI(self, 0x54) == 0) r = send_pause(self, 0);
        break;
    }
    return r;
}

extern "C" {
int fn_801D5E7C(void* self, int mode) {
    return pause_step(self, mode);
}

int fn_801D5FFC(void* self, int flag) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000142);
    int mode;
    if (flag == 0) {
        if (FI(self, 0x50) == 0) return 0;
        mode = 0;
    } else if (FI(self, 0x50) == 0) {
        mode = 1;
    } else {
        mode = 2;
    }
    FI(self, 0x50) = flag;
    int r = pause_step(self, mode);
    FI(self, 0x44) = 1;
    return r;
}

int fn_801D61D8(void* self) {
    if (fn_801CFB04(self) != 0) {
        fn_801CFBFC(0, 0xff000141);
        return 0;
    }
    return FI(self, 0x50);
}

int fn_801D6228(void* self, int* cfg) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000139);
    return fn_801CD844(self, cfg);
}

int fn_801D6288(void* self, int v) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000137);
    FI(self, 0x960) = 0;
    return fn_801DA100(self, 6, 0xc, v, 0);
}

int fn_801D62FC(void* self, unsigned* out) {
    *out = 0;
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000136);
    int r = fn_801DA100(self, 6, 0xb, (int)out, 0);
    if (*out != 0) FI(self, 0x960) = 1;
    return r;
}

int fn_801D6384(void* self) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000135);
    fn_801CCEB4(self, FI(self, 0x1ab4), 1);
    FI(self, 0x44) = 1;
    return 0;
}

int fn_801D63E8(void) {
    return FI(lbl_80280C3C, 0x1fc);
}
}

static inline int stop_play(void* self) {
    if (FI(self, 0x48) == 4) {
        int r = fn_801DA100(self, 7, 7, 0, 0);
        if (r != 0) return r;
    }
    FI(self, 0x48) = 1;
    FI(self, 0x4c) = 1;
    return 0;
}

static inline int get_info(void* self, int* info) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000134);
    return fn_801DA100(self, 0, 9, (int)info, 0);
}

static inline int set_info(void* self, int a, int b) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000135);
    return fn_801DA100(self, 0, 0xa, a, b);
}

static inline int close_player(void* self) {
    fn_801CFA48((char*)self + 0x78);
    fn_801CD9FC(self);
    FI(self, 0x48) = 0;
    FI(self, 0x4c) = 0;
    return fn_801DA154(self, 4);
}

// Closes the player and creates it again from its own creation parameters.
static inline int recreate(void* self) {
    int r = stop_play(self);
    if (r != 0) return r;
    int lk;
    int info[7];
    Cfg cfg;
    char saved[0x190];
    fn_801CFAE4(&lk);
    FI(lbl_80280C3C, 0x1fc) = 1;
    cfg = *(Cfg*)self;
    int first = 0;
    int had = FI(self, 0x9c0);
    if (had != 0) {
        get_info(self, info);
        first = info[5];
    }
    int res = close_player(self);
    if (res == 0) {
        fn_801B0964(saved, (char*)self + 0xb30, 0x190);
        char* nw = (char*)fn_801D6B80(cfg.w, 0);
        if (nw == 0) {
            res = fn_801CFBFC(0, 0xff000202);
        } else {
            fn_801B0964(nw + 0x9a0, saved, 0x190);
            fn_801B0964(nw + 0xb30, saved, 0x190);
            if (had != 0) {
                res = get_info(nw, info);
                if (res == 0) res = set_info(nw, first, info[5]);
                if (res == 0) fn_801D6384(nw);
            }
        }
    }
    FI(lbl_80280C3C, 0x1fc) = 0;
    fn_801CFAC4(&lk);
    if (res != 0) return res;
    return 0;
}

extern "C" {
int fn_801D63F8(void* self) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000133);
    int r = 0;
    if (FI(self, 0x48) != 1) r = recreate(self);
    FI(self, 0x44) = 1;
    return r;
}

int fn_801D66D4(void* self) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000132);
    if (fn_801D862C(self, 0x2f) == 1) {
        fn_801D5E18(self);
    } else {
        FI(self, 0x4c) = 4;
    }
    FI(self, 0x44) = 1;
    return 0;
}

int fn_801D6750(void* self) {
    if (fn_801CFB04(self) != 0) {
        return fn_801CFBFC(0, 0xff000131);
    }
    if (FI(self, 0x48) != 1) recreate(self);
    int r = close_player(self);
    void** tab = (void**)(lbl_80280C3C + 0x204);
    for (int i = 0; i < 8; i++) {
        if (tab[i] == self) tab[i] = 0;
    }
    return r;
}

void fn_801D6A98(void* self, int delta, int arg) {
    FI(self, 0x950) += delta;
    void (*cb)(void*, int, void*) = (void (*)(void*, int, void*))fn_801D862C(self, 0x25);
    if (cb != 0) cb(self, arg, (char*)self + 0x94c);
}

void fn_801D6B0C(void* self, int delta, int arg) {
    FI(self, 0x94c) += delta;
    void (*cb)(void*, int, void*) = (void (*)(void*, int, void*))fn_801D862C(self, 0x24);
    if (cb != 0) cb(self, arg, (char*)self + 0x94c);
}

// cfg word 1 is rounded up to 32; words 15/16 are the work area and its size.
void* fn_801D6B80(int* cfg, int arg) {
    char* work = (char*)cfg[15];
    fn_801DE318(work, 0, (unsigned)cfg[16] >> 2);
    char* p = (char*)(((unsigned long)work + 31) & ~31ul);
    FI(p, 0x4c) = 0;
    FI(p, 0x48) = 0;
    cfg[1] = (cfg[1] + 31) & ~31;
    *(Cfg*)p = *(Cfg*)cfg;
    FI(p, 0x44) = 1;
    FI(p, 0x50) = 0;
    FI(p, 0x54) = 0;
    fn_801CFA5C(p + 0x78);
    fn_801DE318(p + 0x90c, 0, 0x10);
    FI(p, 0x90c) = 0;
    FI(p, 0x910) = 0;
    FI(p, 0x914) = 0;
    FI(p, 0x918) = 0;
    FI(p, 0x91c) = 0;
    FI(p, 0x920) = 0;
    FI(p, 0x924) = 0;
    FI(p, 0x928) = 1;
    FI(p, 0x92c) = 0;
    FI(p, 0x930) = -1;
    FI(p, 0x934) = -1;
    FI(p, 0x938) = -1;
    fn_801DE318(p + 0x94c, 0, 0x10);
    for (int k = 0; k < 10; k++) FI(p, 0x94c + 4 * k) = 0;
    fn_801DE318(p + 0x2918, 0, 0x30);
    for (int i = 0; i < 5; i++) fn_801DAD20(p + 0x2918 + i * 0x20);
    fn_801DAD20(p + 0x29b8);
    fn_801CFCD8(p + 0x98c);
    fn_801B0964(p + 0x9a0, lbl_80280C3C, 0x190);
    fn_801B0964(p + 0xb30, lbl_80280C3C, 0x190);
    fn_801D9D6C(p, p + 0xcc0);
    if (fn_801CDAC8(p, p + 0x1140, cfg) != 0) return 0;
    fn_801DA52C(p, p + 0x1aa0, cfg, arg);
    fn_801D84F0(p + 0x2908);
    if (fn_801DA154(p, 3) != 0) return 0;
    FI(p, 0x4c) = 1;
    FI(p, 0x48) = 1;
    return p;
}
}

static inline int bad_cfg(const int* cfg) {
    if (cfg[1] == 0) return -1;
    if ((unsigned)cfg[16] < 0x29f8) return -1;
    return 0;
}

static inline int free_slot(void** tab) {
    for (int i = 0; i < 8; i++) {
        if (tab[i] == 0) return i;
    }
    return -1;
}

extern "C" {
void* fn_801D6D94(int* cfg, int arg) {
    void** tab = (void**)(lbl_80280C3C + 0x204);
    if (bad_cfg(cfg) != 0) {
        fn_801CFBFC(0, 0xff000203);
        return 0;
    }
    int idx = free_slot(tab);
    if (idx == -1) return 0;
    void* p = fn_801D6B80(cfg, arg);
    tab[idx] = p;
    return p;
}
}
