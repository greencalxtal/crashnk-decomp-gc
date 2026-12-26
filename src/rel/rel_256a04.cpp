// REL unit .text 0x256A04..0x256E98: text/binary writer
// primitives over the stream at arg0 (mode +0xC, stream
// +0x80, indent depth +0x78, pending-indent byte +0x74).
// fn_1_256A04 emits the pending indent ("  " per level
// from lbl_1_rodata_19BD8); fn_1_256A7C newline/depth;
// fn_1_256AE4 bool ("TRUE "/"FALSE " text, byte binary);
// fn_1_256BC8 float (fn_1_238074 text, byte-swapped
// fn_1_2381C4 binary); fn_1_256CC0 int (fn_1_238008
// text, byte-swapped binary); fn_1_256DA8 string
// (fn_1_252590 dup sanitized + free in text mode).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_rodata_19BD8[];
extern char lbl_1_rodata_19BDC[];
extern char lbl_1_rodata_19BE0[];
extern char lbl_1_rodata_19BE8[];
extern char lbl_1_rodata_19BF0[];

extern "C" {
void fn_1_256A04(void* arg0);
void fn_1_256A7C(void* arg0, s32 arg1);
void* fn_1_256AE4(void* arg0, u8 arg1);
void* fn_1_256BC8(void* arg0, f32 arg1);
void* fn_1_256CC0(void* arg0, u32 arg1);
void* fn_1_256DA8(void* arg0, void* arg1);
void fn_1_237F48(void* stream, const char* str);
void fn_1_237F08(void* stream, s8 value);
void* fn_1_238074(void* stream, f32 value);
void* fn_1_238008(void* stream, u32 value);
void fn_1_2381C4(void* stream, void* data, s32 size);
char* fn_1_252590(void* a, void* str);
void fn_1_236D24(void* p);
}

static void indent256A04(char* arg0) {
    if (*(u8*)(arg0 + 0x74) != 0) {
        for (s32 i = 0; i < *(s32*)(arg0 + 0x78); i++) {
            fn_1_237F48(*(void**)(arg0 + 0x80), lbl_1_rodata_19BD8);
        }
        *(u8*)(arg0 + 0x74) = 0;
    }
}

extern "C" void fn_1_256A04(void* arg0_) {
    indent256A04((char*)arg0_);
}

extern "C" void fn_1_256A7C(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    if (*(s32*)(arg0 + 0xC) == 0) {
        fn_1_237F48(*(void**)(arg0 + 0x80), lbl_1_rodata_19BDC);
    }
    *(s32*)(arg0 + 0x78) = *(s32*)(arg0 + 0x78) + arg1;
    *(u8*)(arg0 + 0x74) = 1;
}

extern "C" void* fn_1_256AE4(void* arg0_, u8 arg1) {
    char* arg0 = (char*)arg0_;
    switch (*(s32*)(arg0 + 0xC)) {
    case 0:
        indent256A04(arg0);
        fn_1_237F48(*(void**)(arg0 + 0x80),
                    arg1 != 0 ? lbl_1_rodata_19BE0 : lbl_1_rodata_19BE8);
        break;
    case 1:
        fn_1_237F08(*(void**)(arg0 + 0x80), (s8)(arg1 != 0 ? 1 : 0));
        break;
    }
    return arg0_;
}

extern "C" void* fn_1_256BC8(void* arg0_, f32 arg1) {
    char* arg0 = (char*)arg0_;
    switch (*(s32*)(arg0 + 0xC)) {
    case 0:
        indent256A04(arg0);
        fn_1_237F48(fn_1_238074(*(void**)(arg0 + 0x80), arg1),
                    lbl_1_rodata_19BF0);
        break;
    case 1: {
        f32 raw = arg1;
        u8* b = (u8*)&raw;
        u8 rev[4];
#ifdef PORT  // the stream is little-endian, like the host
        for (int i = 0; i < 4; i++) rev[i] = b[i];
#else
        rev[0] = b[3];
        rev[1] = b[2];
        rev[2] = b[1];
        rev[3] = b[0];
#endif
        fn_1_2381C4(*(void**)(arg0 + 0x80), rev, 4);
        break;
    }
    }
    return arg0_;
}

extern "C" void* fn_1_256CC0(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    switch (*(s32*)(arg0 + 0xC)) {
    case 0:
        indent256A04(arg0);
        fn_1_237F48(fn_1_238008(*(void**)(arg0 + 0x80), arg1),
                    lbl_1_rodata_19BF0);
        break;
    case 1: {
#ifdef PORT  // the stream is little-endian, like the host
        u32 v = arg1;
#else
        u32 v = (arg1 << 24) + ((arg1 << 8) & 0xFF0000) +
                ((arg1 >> 8) & 0xFF00) + (arg1 >> 24);
#endif
        fn_1_2381C4(*(void**)(arg0 + 0x80), &v, 4);
        break;
    }
    }
    return arg0_;
}

extern "C" void* fn_1_256DA8(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    switch (*(s32*)(arg0 + 0xC)) {
    case 0: {
        indent256A04(arg0);
        char* tmp = fn_1_252590(arg0_, arg1);
        fn_1_237F48(*(void**)(arg0 + 0x80), tmp);
        fn_1_237F48(*(void**)(arg0 + 0x80), lbl_1_rodata_19BF0);
        fn_1_236D24(tmp);
        break;
    }
    case 1:
        fn_1_237F48(*(void**)(arg0 + 0x80), (const char*)arg1);
        fn_1_237F08(*(void**)(arg0 + 0x80), 0);
        break;
    }
    return arg0_;
}
