// cri unit .text 0x801D138C-0x801D16A8: consumes as much of data as one demux step allows; *used gets the byte count.
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
int fn_801D0710(void* self, const unsigned char* data, int size, int mode);
int fn_801B16C0(int h, const unsigned char* p, int size, int* consumed, int* flags);
int fn_801CFBFC(void* self, unsigned code);
int fn_801B1A48(int h, int* out);
int fn_801CE3C4(void* self);
int fn_801CE36C(void* self);
int fn_801B1918(const unsigned char* p);
int fn_801D111C(void* self, unsigned char* data, int size, int* used, int* result);
void fn_801B0964(void* dst, const void* src, int n);
}

extern "C" int fn_801D138C(void* self, unsigned char* data, int size, int* used, int mode) {
    int ret = 0;
    *used = 0;
    int h = FI(FP(self, 0x1aec), 0);
    if (fn_801D0710(self, data, size, mode) == 0) return 0;
    int consumed, flags;
    if (fn_801B16C0(h, data, size, &consumed, &flags) != 0) {
        ret = fn_801CFBFC(self, 0xFF000D03);
    }
    if (flags & 0x20000) {
        char* base = (char*)FP(self, 0x2908);
        char* e = 0;
        if (base != 0 && FI(FP(self, 0x1aec), 0x14) <= 0) e = base + 0x8a0;
        if (e != 0 && FI(e, 0) == 0) {
            int hdr[8];
            char* dst = e + 0x24;
            fn_801B1A48(h, hdr);
            int n = size < 0xb0 ? size : 0xb0;
            if (hdr[3] > 0) {
                FI(dst, 0x160) = n;
                fn_801B0964(dst, data, n);
            } else if (hdr[2] > 0) {
                FI(dst, 0x164) = n;
                fn_801B0964(dst + 0xb0, data, n);
            }
        }
    }
    if (flags == 0x80000 && fn_801CE3C4(self) != 0) {
        char* st = (char*)FP(self, 0x1aec);
        FI(st, 0x14) = FI(st, 0x14) + 1;
        *used = 4;
        return ret;
    }
    if (flags == 0x80000 && fn_801CE36C(self) != 0) {
        *used = 4;
        return ret;
    }
    if (flags == 0) {
        int need = FI(self, 0x28);
        if (size >= need + 3) {
            int i;
            for (i = 0; i < need; i++) {
                if (data[i] != 0) break;
            }
            if (i >= need) {
                *used = need;
                return ret;
            }
        }
        int n = 0;
        while (size >= 4) {
            if (fn_801B1918(data) & 0xD0000) {
                *used = n;
                return ret;
            }
            n++;
            data++;
            size--;
        }
        if (size > 0 && size < 4) {
            char* q = (char*)self + FI(self, 0x1af4) * 0x74;
            if (!(FI(q, 0x1150) == 0 && (FI(q, 0x1160) != 0 || FI(q, 0x1164) != 0)) &&
                (unsigned)(data + size) == (unsigned)(FI(q, 0x1158) + FI(q, 0x115c))) {
                n += size;
            }
        }
        *used = n;
    } else if (!(flags & 0x40000)) {
        ret = fn_801CFBFC(self, 0xFF000D05);
    } else {
        int plen, res;
        ret = fn_801D111C(self, data + consumed, size - consumed, &plen, &res);
        if (res == 1) *used = consumed + plen;
    }
    return ret;
}
