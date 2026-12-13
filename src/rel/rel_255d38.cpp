// REL unit .text 0x255D38..0x255EA8: search over the
// stream at arg0+0x78 keyed by *(arg0+0xC). Case 0:
// repeatedly fetch triples with fn_1_2559BC into a
// fn_1_252A18 buffer and count until fn_1_25274C matches
// arg1 (or the stream ends, returning -1). Case 1:
// builds an 8-byte pattern (0x12ABCDEF and
// fn_1_252774(arg1,0x12AC0000) copied via fn_1_2395AC)
// and counts partial matches byte by byte. Other cases
// return -1.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
extern "C" {
s32 fn_1_255D38(void* arg0, void* arg1);
void fn_1_252A18(void* buf);
u8 fn_1_2375F4(void* p);
void fn_1_2559BC(void* self, void* buf);
s32 fn_1_25274C(void* a, void* b);
void* fn_1_2528AC(void* buf, s16 n);
s32 fn_1_252774(void* a, s32 b);
void fn_1_2395AC(void* dst, void* src, s32 n);
void fn_1_237940(void* p, u8* out);
}

extern "C" s32 fn_1_255D38(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    switch (*(s32*)(arg0 + 0xC)) {
    case 0: {
        u32 buf[3];
        fn_1_252A18(buf);
        s32 result = 0;
        while (fn_1_2375F4(*(void**)(arg0 + 0x78)) != 0) {
            fn_1_2559BC(arg0_, buf);
            if (fn_1_25274C(buf, arg1) != 0) {
                fn_1_2528AC(buf, -1);
                return result;
            }
            result++;
        }
        fn_1_2528AC(buf, -1);
        return -1;
    }
    case 1: {
        s32 tmpA = 0x12ABCDEF;
        s32 tmpB = fn_1_252774(arg1, 0x12AC0000);
        s8 pattern[8];
        fn_1_2395AC(pattern, &tmpA, 4);
        fn_1_2395AC(pattern + 4, &tmpB, 4);
        s32 result = 0;
        s32 matched = 0;
        for (;;) {
            u8 byte;
            fn_1_237940(*(void**)(arg0 + 0x78), &byte);
            if ((s8)byte == pattern[matched]) {
                matched++;
                if (matched == 8) {
                    return result;
                }
            } else {
                result += matched;
                matched = 0;
                result++;
            }
            if (fn_1_2375F4(*(void**)(arg0 + 0x78)) == 0) {
                return -1;
            }
        }
    }
    default:
        return -1;
    }
}
