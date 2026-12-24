// cri unit .text 0x801D111C-0x801D138C: demuxes one packet: user stream if one is registered, else the handler table.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801B19B0(int h, int* out);
int fn_801CFBFC(void* self, unsigned code);
void fn_801B0964(void* dst, const void* src, int n);
extern int lbl_80280E60[];
// per-stream-type packet handlers; the argument count varies by entry
extern int (*lbl_801EBE08[])(void* self, int idx, char* data, int size, int extra);
}

struct Sj;
struct SjVt {
    char pad[0x18];
    void (*get)(Sj*, int, int, int*);
    void (*unget)(Sj*, int, int*);
    void (*put)(Sj*, int, int*);
    int (*num)(Sj*, int);
};
struct Sj {
    SjVt* vt;
};

typedef void (*Cb)(void*, int);

extern "C" int fn_801D111C(void* self, char* data, int size, int* used, int* result) {
    int hdr[8];
    int ret = 0;
    *used = 0;
    *result = 0;
    char* st = (char*)FP(self, 0x1aec);
    if (fn_801B19B0(FI(st, 0), hdr) != 0) {
        ret = fn_801CFBFC(self, 0xFF000D06);
    }
    int len = hdr[7];
    int id = hdr[0];
    int type = hdr[1];
    if (len < 0) return fn_801CFBFC(self, 0xFF000D0E);
    if (len == 0) {
        *used = 0;
        *result = 1;
        return 0;
    }
    if (size < len) return 0;

    Sj* sj = (Sj*)FP(st + id * 4, -0x2bc);
    if (sj != 0) {
        void* arg = FP(st, 0x148);
        Cb cb = (Cb)FP(st, 0x144);
        int done = 0;
        if (sj->vt->num(sj, 0) >= len) {
            int a[2], b[2];
            char* src = data;
            sj->vt->get(sj, 0, len, a);
            fn_801B0964((void*)a[0], src, a[1]);
            sj->vt->put(sj, 1, a);
            if (a[1] != 0) {
                int rest = len - a[1];
                src += a[1];
                if (rest > 0) {
                    sj->vt->get(sj, 0, rest, b);
                    fn_801B0964((void*)b[0], src, b[1]);
                    sj->vt->put(sj, 1, b);
                    if (b[1] != rest) lbl_80280E60[0]++;
                }
                done = 1;
            }
        }
        if (done == 1 && cb != 0) cb(arg, id);
        *result = done;
    } else {
        *result = lbl_801EBE08[type](self, hdr[2], data, len, hdr[5]);
    }
    int res = *result;
    if (res == 1) {
        *used = len;
    } else if (res != 0) {
        ret = res;
    }
    return ret;
}
