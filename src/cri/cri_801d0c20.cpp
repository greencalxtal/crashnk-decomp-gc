// cri unit .text 0x801D0C20-0x801D0F1C: appends a video packet to the ring buffer of slot self+0x1af8.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801D862C(void* self, int k);
int fn_801B1AE0(int h, int* out, int i);
int fn_801CD670(void* self, int idx, int* out);
int fn_801CD3C8(void* self, int idx, int v);
int fn_801D7FC0(void* self, int idx, int* args);
void fn_801B0964(void* dst, const void* src, int n);
}

extern "C" int fn_801D0C20(void* self, int id, unsigned char* data, int size, int extra) {
    if (fn_801D862C(self, 5) == 0) return 1;
    char* st = (char*)FP(self, 0x1aec);
    if (FI(st, 0x28) == -1) {
        int v = id;
        if (fn_801D862C(self, 0x3b) == 2) {
            char* s = (char*)FP(self, 0x1aec);
            int m8 = 0;
            int m4 = 0;
            int h = FI(s, 0);
            for (int i = 0; i < 3; i++) {
                int b[8];
                fn_801B1AE0(h, b, i);
                if (b[2] > m8) m8 = b[2];
                if (b[3] > m4) m4 = b[3];
            }
            FI(s, 0x8) = m8;
            FI(s, 0x4) = m4;
            if (FI(s, 0x4) >= 2) v = 2;
        }
        FI(st, 0x28) = v;
    }
    if (FI(st, 0x20) == -1) FI(st, 0x20) = id;
    int next = fn_801D862C(self, 0x1d);
    if (next != -1) {
        int hit = fn_801D862C(self, 0x37) != 0 ? id < FI(st, 0x18) : FI(st, 0x20) == id;
        if (hit && FI(st, 0x28) != next && size >= 4 && data[0] == 0 && data[1] == 0 &&
            data[2] == 1 && (data[3] == 0xB3 || data[3] == 0xB8)) {
            FI(st, 0x28) = next;
        }
    }
    FI(st, 0x18) = id;
    if (FI(st, 0x28) != id) return 1;

    int idx = FI(self, 0x1af8);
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
