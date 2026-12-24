// main_rel unit .text 0x8A930-0x8AAF8 (fn_1_8A930, fn_1_8A970, fn_1_8AAA8)
// Object bitmask at +0xA4, int tables at +0x1C (src) and +0x3C (dst), flag
// bytes at +0xA8. fn_1_8A970 orders the set bits by table value (bubble
// sort, descending) and pushes them to the handle at lbl_1_bss_C50C.
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
#define FLD(p, off, T) (*(T*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_1_bss_C50C;
void fn_1_3E75C(void* h, s32 a, s32 b, s32 c);
}

extern "C" void fn_1_8A930(void* self, s32 i, s32 j) {
    FLD(self, 0x3C + 4 * i, s32) += FLD(self, 0x1C + 4 * j, s32);
    FLD(self, 0xA4, s32) |= (s32)((u32)1 << i);
    FLD(self, 0xA8 + i, u8) = 1;
}

extern "C" void fn_1_8A970(void* self, s32 n) {
    s32 buf[26];
    s32 cnt = 0;
    for (s32 k = 0; k < 26; k++) {
        if (FLD(self, 0xA4, s32) & (s32)((u32)1 << k)) {
            buf[cnt++] = k;
        }
    }
    s32 sorted;
    do {
        sorted = 1;
        for (s32 j = 1; j < n; j++) {
            if (FLD(self, 0x3C + 4 * buf[j - 1], s32) < FLD(self, 0x3C + 4 * buf[j], s32)) {
                s32 t = buf[j - 1];
                buf[j - 1] = buf[j];
                buf[j] = t;
                sorted = 0;
            }
        }
    } while (!sorted);

    void* h = lbl_1_bss_C50C;
    s32 i = 0;
    for (; i < n; i++) {
        fn_1_3E75C(h, buf[i], i, FLD(self, 0x3C + 4 * buf[i], s32));
    }
    for (; i < 8; i++) {
        fn_1_3E75C(h, -1, i, 0);
    }
}

extern "C" s32 fn_1_8AAA8(void* self, s32 idx) {
    s32 key = FLD(self, 0x3C + 4 * idx, s32);
    s32 count = 0;
    for (s32 i = 0; i < 26; i++) {
        if (i != idx && FLD(self, 0x3C + 4 * i, s32) > key) {
            count++;
        }
    }
    return count + 1;
}
