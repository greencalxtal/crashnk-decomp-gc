// cri unit .text 0x801D08BC-0x801D0C20: copies a packet into the stream of its slot and fires the callbacks.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801CF930(void* self, int idx, char* data, int size, int* flag);
void fn_801CD7DC(void* self, int idx, int slot, int* out);
void fn_801B0964(void* dst, const void* src, int n);
extern int lbl_80280E60[];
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

// Writes size bytes into the stream, in up to two chunks. Returns 0 if it could not start.
static inline int sj_write(Sj* sj, const char* src, int size) {
    int a[2], b[2];
    if (sj->vt->num(sj, 0) < size) return 0;
    sj->vt->get(sj, 0, size, a);
    fn_801B0964((void*)a[0], src, a[1]);
    sj->vt->put(sj, 1, a);
    if (a[1] == 0) return 0;
    size -= a[1];
    src += a[1];
    if (size > 0) {
        sj->vt->get(sj, 0, size, b);
        fn_801B0964((void*)b[0], src, b[1]);
        sj->vt->put(sj, 1, b);
        if (b[1] != size) lbl_80280E60[0]++;
    }
    return 1;
}

extern "C" int fn_801D08BC(void* self, int idx, char* data, int size) {
    int flag;
    int out[4];
    int ret;
    if (fn_801CF930(self, idx, data, size, &flag) != 0) {
        if (flag != 0 && FI(self, 0x1b00) != 8) {
            fn_801CD7DC(self, FI(self, 0x1b00), 0, out);
            Sj* sj = (Sj*)out[0];
            Cb cb = (Cb)out[1];
            Cb cb2 = (Cb)out[2];
            // the chunk starts 0x12 bytes before the payload
            if (sj != 0 && sj_write(sj, data - 0x12, size + 0x12) == 1) {
                if (cb != 0) cb(self, 0);
                if (cb2 != 0) cb2((void*)out[3], 0);
            }
        }
        return 1;
    }
    if (FI(self, 0x1b00) == 8) {
        ret = 1;
    } else {
        fn_801CD7DC(self, FI(self, 0x1b00), idx, out);
        Sj* sj = (Sj*)out[0];
        Cb cb = (Cb)out[1];
        Cb cb2 = (Cb)out[2];
        if (sj == 0) {
            ret = 1;
        } else {
            ret = sj_write(sj, data, size);
            if (ret == 1) {
                if (cb != 0) cb(self, idx);
                if (cb2 != 0) cb2((void*)out[3], idx);
            }
        }
    }
    return ret;
}
