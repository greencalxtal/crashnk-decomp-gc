// cri unit .text 0x801D0F1C-0x801D111C: appends an audio packet to the ring buffer of slot self+0x1afc.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801D862C(void* self, int k);
int fn_801CD670(void* self, int idx, int* out);
int fn_801CD3C8(void* self, int idx, int v);
int fn_801D7FC0(void* self, int idx, int* args);
void fn_801B0964(void* dst, const void* src, int n);
}

extern "C" int fn_801D0F1C(void* self, int id, char* data, int size, int extra) {
    if (fn_801D862C(self, 6) == 0) return 1;
    char* st = (char*)FP(self, 0x1aec);
    if (FI(st, 0x2c) == -1) FI(st, 0x2c) = id;
    if (FI(st, 0x24) == -1) FI(st, 0x24) = id;
    int next = fn_801D862C(self, 0x1e);
    if (next != -1) {
        int hit = fn_801D862C(self, 0x37) != 0 ? id < FI(st, 0x1c) : FI(st, 0x24) == id;
        if (hit) FI(st, 0x2c) = next;
    }
    FI(st, 0x1c) = id;
    if (FI(st, 0x2c) != id) return 1;
    if (extra >= 0) {
        if (extra < FI(st, 0xc)) FI(st, 0xc) = extra;
        if (extra < FI(st, 0x10)) FI(st, 0x10) = extra;
        extra -= FI(st, 0xc);
    }

    int idx = FI(self, 0x1afc);
    int r[7];
    int err = fn_801CD670(self, idx, r);
    if (err != 0) return err;
    char* p1 = (char*)r[0];
    int n1 = r[1];
    if (size > n1 + r[3]) return 0;
    if (size <= n1) {
        fn_801B0964(p1, data, size);
    } else {
        fn_801B0964(p1, data, n1);
        fn_801B0964((void*)r[2], data + n1, size - n1);
    }
    err = fn_801CD3C8(self, idx, size);
    if (err != 0) return err;
    if (extra >= 0) {
        int args[3];
        args[0] = extra;
        args[1] = (int)p1;
        args[2] = size;
        err = fn_801D7FC0(self, idx, args);
        if (err != 0) return err;
    }
    return 1;
}
