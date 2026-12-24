// CRI ADX: stream slot reset, ADXT silence insert, header probes and the
// discard helper (.text 0x801A29CC..0x801A2DB0).

struct Ck {
    unsigned char* data;
    int len;
};

#define VT(o, off) (*(void***)(o))[(off) / 4]
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" {
void fn_8019D7E8(void);  // lock
void fn_8019D7C8(void);  // unlock
void fn_801987B0(void);
void ADXT_ExecHndl(void* self);
void fn_801A5F5C(void);
int fn_801A5E9C(void* c);
void fn_801A32D0(void* self, int* a, int* b);
int fn_8019DCD8(const unsigned char* data, int len, short* hdrSize, signed char* type, signed char* bits,
                signed char* blk, signed char* ch, int* rate, int* total, int* spb);
void fn_801AB328(void* src, int n, void* dst, void* rest);
void* memset(void*, int, unsigned long);
extern char lbl_80263E00[];
extern int lbl_8025F3B0;
extern char lbl_8025F3B4[];  // 16 ADXT slots of 0xC0
extern int lbl_80264C60;
extern int lbl_80264C64;     // server re-entry guard
extern int lbl_80264C8C;
}

extern "C" int fn_801A29CC(void) {
    memset(lbl_80263E00, 0, 0xE60);
    return 1;
}

// fill up to n samples of silence into the decoder's input joint
extern "C" int fn_801A2A00(void* adxt, int nch, int n) {
    void* sj = FLD(void*, adxt, 0x14);
    if (sj == 0) return 0;
    int blk = nch * 0x12;
    int len = n / 32 * blk;
    int done = 0;
    int want = len;
    for (int i = 0; i < 2; i++) {
        Ck ck, rest;
        ((void (*)(void*, int, int, Ck*))VT(sj, 0x18))(sj, 0, want, &ck);
        int cnt = ck.len / blk * blk;
        memset(ck.data, 0, cnt);
        fn_801AB328(&ck, cnt, &ck, &rest);
        ((void (*)(void*, int, Ck*))VT(sj, 0x20))(sj, 1, &ck);
        ((void (*)(void*, int, Ck*))VT(sj, 0x1C))(sj, 0, &rest);
        want -= cnt;
        done += cnt;
    }
    return done / blk * 32;
}

// 0x8001 = ADX end marker
extern "C" int fn_801A2B80(const unsigned char* data, int size, int* out) {
    if (size < 2) return 0;
    if (data[0] != 0x80 || data[1] != 0x01) return 0;
    *out = size;
    return 1;
}

// 0x8000 = ADX header: report its size
extern "C" int fn_801A2BB0(const unsigned char* data, int size, int* out) {
    short hdrSize;
    signed char type, bits, blk, ch;
    int rate, total, spb;
    if (size < 2) return 0;
    if (data[0] != 0x80 || data[1] != 0x00) return 0;
    if (fn_8019DCD8(data, size, &hdrSize, &type, &bits, &blk, &ch, &rate, &total, &spb) < 0) return 0;
    *out = hdrSize;
    return 1;
}

extern "C" void fn_801A2C44(void* adxt, int v) {
    FLD(int, adxt, 0x88) = v;
}

extern "C" int fn_801A2C4C(void* adxt, int n) {
    if (FLD(signed char, adxt, 0x72) == 0) return 0;
    int ret = fn_801A5E9C(FLD(void*, adxt, 0xC));
    fn_8019D7E8();
    if (lbl_80264C64 != 0) {
        fn_8019D7C8();
    } else {
        lbl_80264C64 = 1;
        fn_8019D7C8();
        fn_8019D7E8();
        fn_801987B0();
        lbl_80264C64 = 2;
        for (int i = 0; i < 16; i++) {
            char* p = lbl_8025F3B4 + i * 0xC0;
            if (*p == 1) ADXT_ExecHndl(p);
        }
        lbl_80264C64 = 3;
        fn_801A5F5C();
        lbl_80264C64 = 0;
        fn_8019D7C8();
    }
    int save = lbl_80264C60;
    lbl_80264C60 = 0;
    int a, b;
    fn_801A32D0(adxt, &a, &b);
    float r = (float)a / (float)b;
    lbl_80264C60 = save;
    FLD(unsigned int, adxt, 0x9C) = (float)lbl_80264C8C * r;
    FLD(int, adxt, 0xA0) = lbl_8025F3B0;
    return ret;
}
