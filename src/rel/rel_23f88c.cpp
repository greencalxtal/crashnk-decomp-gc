// REL unit .text 0x23F88C..0x23FC08: entry list helpers.
// fn_1_23F88C flushes unflagged entries (byte at +i+0x10)
// through fn_1_23960C/fn_1_23A1C8, then appends a padded
// copy of arg1; fn_1_23FA04 pops the last entry;
// fn_1_23FA88 appends a formatted "arg1[: arg2]" entry.
// Entry i's data word is at base+i*4+0x1C, its flag byte at
// base+i+0x10 (byte offsets from the retail asm).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern char lbl_1_rodata_17B60[];
extern char lbl_1_rodata_17B64[];

extern "C" {
void fn_1_23F88C(void* arg0, void* arg1);
s32 fn_1_23FA04(s32* arg0);
void fn_1_23FA88(s32* arg0, void* arg1, void* arg2);
char* fn_1_236CD0(s32 size, int align);
void fn_1_236D24(void* p);
void* fn_1_23939C(void* dst, void* fmt, ...);
void fn_1_23958C(char* dst, void* src);
s32 fn_1_2395CC(u8* s);
s32 fn_1_23960C(s32 arg);
void fn_1_23A1C8(void* list, void* entry, int one, s32* out);
}

static inline void padSpaces(char* buf, s32 count) {
    s32 var_r5 = 0;
    if (count > 0) {
        s32 temp_r4 = count - 8;
        if (count > 8) {
            u32 var_ctr = (u32)(temp_r4 + 7) >> 3;
            if (temp_r4 > 0) {
                do {
                    char* p = buf + var_r5;
                    var_r5 += 8;
                    p[0] = 0x20;
                    p[1] = 0x20;
                    p[2] = 0x20;
                    p[3] = 0x20;
                    p[4] = 0x20;
                    p[5] = 0x20;
                    p[6] = 0x20;
                    p[7] = 0x20;
                    var_ctr--;
                } while (var_ctr != 0);
            }
        }
        char* var_r3 = buf + var_r5;
        s32 var_ctr_2 = count - var_r5;
        if (var_r5 < count) {
            do {
                *var_r3 = 0x20;
                var_r3 += 1;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
}

extern "C" void fn_1_23F88C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    s32 var_r26 = 0;
    char* var_r28 = arg0;
    for (;;) {
        s32 temp_r3 = *(s32*)(arg0 + 0);
        if (var_r26 > temp_r3) {
            break;
        }
        s32 temp_r27 = var_r26 + 0x10;
        if (*(u8*)(arg0 + temp_r27) == 0) {
            s32 spC = fn_1_23960C(*(s32*)(var_r28 + 0x1C));
            fn_1_23A1C8(arg0 + 4,
                        (void*)((char*)*(void**)(arg0 + 0xC) +
                                *(s32*)(arg0 + 8) * 4),
                        1, &spC);
            *(u8*)(arg0 + temp_r27) = 1;
        }
        var_r28 += 4;
        var_r26 += 1;
    }
    *(s32*)(arg0 + 0) = *(s32*)(arg0 + 0) + 1;
    s32 temp_r28 = *(s32*)(arg0 + 0) * 3;
    char* buf = fn_1_236CD0(temp_r28 + (fn_1_2395CC((u8*)arg1) + 1), 0x1A);
    padSpaces(buf, temp_r28);
    fn_1_23958C(buf + temp_r28, arg1);
    s32 sp8 = (s32)buf;
    fn_1_23A1C8(arg0 + 4,
                (void*)((char*)*(void**)(arg0 + 0xC) + *(s32*)(arg0 + 8) * 4),
                1, &sp8);
    *(s32*)(arg0 + 0) = *(s32*)(arg0 + 0) - 1;
}

extern "C" s32 fn_1_23FA04(s32* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_236D24(*(void**)(arg0 + *arg0_ * 4 + 0x1C));
    s32 temp_r4 = *arg0_;
    if (*(u8*)(arg0 + temp_r4 + 0x10) == 0) {
        *arg0_ = temp_r4 - 1;
        return 0;
    }
    *arg0_ = temp_r4 - 1;
    if (*arg0_ >= 0) {
        *(u8*)(arg0 + *arg0_ + 0x10) = 1;
    }
    return 1;
}

extern "C" void fn_1_23FA88(s32* arg0_, void* arg1, void* arg2) {
    char* arg0 = (char*)arg0_;
    char buf[0x118];
    int useSingle;
    if (arg2 == 0) {
        useSingle = 1;
    } else {
        s32 len2 = fn_1_2395CC((u8*)arg2);
        s32 len1 = fn_1_2395CC((u8*)arg1);
        useSingle = len1 + len2 > 0xBE;
    }
    if (useSingle) {
        fn_1_23939C(buf, lbl_1_rodata_17B60, arg1);
    } else {
        fn_1_23939C(buf, lbl_1_rodata_17B64, arg1, arg2);
    }
    s32 old = *arg0_;
    *arg0_ = old + 1;
    s32 temp_r29 = *arg0_ * 3;
    char* bufAlloc =
        fn_1_236CD0(temp_r29 + (fn_1_2395CC((u8*)buf) + 1), 0x1A);
    padSpaces(bufAlloc, temp_r29);
    fn_1_23958C(bufAlloc + temp_r29, buf);
    *(void**)(arg0 + *arg0_ * 4 + 0x1C) = bufAlloc;
    *(u8*)(arg0 + *arg0_ + 0x10) = 0;
}
