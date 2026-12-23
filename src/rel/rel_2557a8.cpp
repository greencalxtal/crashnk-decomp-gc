// REL unit .text 0x2557A8..0x255C2C: stream token
// readers over the mode word at arg0+0xC (0 = text via
// fn_1_2379C0 into arg0+0x10, 1 = binary via
// fn_1_237940/fn_1_255F44). fn_1_2557A8 reads a bool
// ("TRUE" text or nonzero byte); fn_1_25585C fetches a
// token through fn_1_2527CC/fn_1_25277C+fn_1_25276C and
// aborts via fn_1_2417DC(fn_1_23960C(formatted)) when it
// does not match arg1 (fn_1_25269C); fn_1_2559BC fetches
// a token into arg1; fn_1_255A80 splits a float read
// into int/frac parts (floor/ceil by sign);
// fn_1_255B18 reads angle + vec3 and scales vec by
// sin(0.5*angle) with cos at out+0 (lbl_1_rodata_19B68).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
typedef signed short s16;

extern char lbl_1_rodata_19B08[];
extern char lbl_1_rodata_19B10[];
extern char lbl_1_rodata_19B50[];
extern float lbl_1_rodata_19B64;
extern float lbl_1_rodata_19B68;

extern "C" {
void* fn_1_2557A8(void* arg0, s8* arg1);
void fn_1_25585C(void* arg0, void* arg1);
void* fn_1_2559BC(void* arg0, void* arg1);
void* fn_1_255A80(void* arg0, void* arg1);
void* fn_1_255B18(void* arg0, void* arg1);
void fn_1_2379C0(void* src, void* dst);
void fn_1_237940(void* src, u8* out);
s32 fn_1_239428(void* a, const char* b);
void fn_1_252A18(void* buf);
void fn_1_2527CC(void* buf, void* str);
void fn_1_25277C(void* buf, s32 value);
void fn_1_25276C(void* buf, s32 flag);
s32 fn_1_25269C(void* a, void* b);
char* fn_1_2528A4(void* buf);
void fn_1_23939C(char* dst, const char* fmt, ...);
char* fn_1_23960C(const char* text);
void fn_1_2417DC(char* msg);
void* fn_1_2528AC(void* buf, s16 n);
void fn_1_255F44(void* self, s32* out);
void fn_1_255EA8(void* self, f32* out);
double floor(double x);
double ceil(double x);
double cos(double x);
double sin(double x);
}

extern "C" void* fn_1_2557A8(void* arg0_, s8* arg1) {
    char* arg0 = (char*)arg0_;
    switch (*(s32*)(arg0 + 0xC)) {
    case 0:
        fn_1_2379C0(*(void**)(arg0 + 0x78), arg0 + 0x10);
        if (fn_1_239428(arg0 + 0x10, lbl_1_rodata_19B08) == 0) {
            *arg1 = 1;
        } else {
            *arg1 = 0;
        }
        break;
    case 1: {
        u8 byte;
        fn_1_237940(*(void**)(arg0 + 0x78), &byte);
        *arg1 = (s8)byte != 0 ? 1 : 0;
        break;
    }
    }
    return arg0_;
}

extern "C" void fn_1_25585C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf[3];
    fn_1_252A18(buf);
    switch (*(s32*)(arg0 + 0xC)) {
    case 0:
        fn_1_2379C0(*(void**)(arg0 + 0x78), arg0 + 0x10);
        fn_1_2527CC(buf, arg0 + 0x10);
        break;
    case 1: {
        s32 v1;
        fn_1_255F44(arg0_, &v1);
        if (v1 == 0x12ABCDEF) {
            s32 v2;
            fn_1_255F44(arg0_, &v2);
            fn_1_25277C(buf, v2);
            fn_1_25276C(buf, 1);
        } else {
            fn_1_25277C(buf, v1);
            fn_1_25276C(buf, 0);
        }
        break;
    }
    }
    if (fn_1_25269C(buf, arg1) != 0) {
        char msgBuf[512];
        if (fn_1_2528A4(arg1) != 0 && fn_1_2528A4(buf) != 0) {
            fn_1_23939C(msgBuf, lbl_1_rodata_19B10, fn_1_2528A4(arg1),
                        fn_1_2528A4(buf));
        } else {
            fn_1_23939C(msgBuf, lbl_1_rodata_19B50);
        }
        fn_1_2417DC(fn_1_23960C(msgBuf));
    }
    fn_1_2528AC(buf, -1);
}

extern "C" void* fn_1_2559BC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    switch (*(s32*)(arg0 + 0xC)) {
    case 0:
        fn_1_2379C0(*(void**)(arg0 + 0x78), arg0 + 0x10);
        fn_1_2527CC(arg1, arg0 + 0x10);
        break;
    case 1: {
        s32 v1;
        fn_1_255F44(arg0_, &v1);
        if (v1 == 0x12ABCDEF) {
            s32 v2;
            fn_1_255F44(arg0_, &v2);
            fn_1_25277C(arg1, v2);
            fn_1_25276C(arg1, 1);
        } else {
            fn_1_25277C(arg1, v1);
            fn_1_25276C(arg1, 0);
        }
        break;
    }
    }
    return arg0_;
}

extern "C" void* fn_1_255A80(void* arg0, void* arg1_) {
    char* arg1 = (char*)arg1_;
    f32 value;
    fn_1_255EA8(arg0, &value);
    f32 t;
    if (value > 0.0f) {
        t = (f32)floor(value);
    } else {
        t = (f32)ceil(value);
    }
    *(s32*)(arg1 + 0) = (s32)t;
    *(f32*)(arg1 + 4) = value - t;
    return arg0;
}

extern "C" void* fn_1_255B18(void* arg0, void* arg1_) {
    char* arg1 = (char*)arg1_;
    f32 angle;
    f32 vec[3];
    fn_1_255EA8(arg0, &angle);
    fn_1_255EA8(arg0, &vec[0]);
    fn_1_255EA8(arg0, &vec[1]);
    fn_1_255EA8(arg0, &vec[2]);
    f32 ambient;
    f32 cosv = (f32)cos(lbl_1_rodata_19B68 * angle);
    f32 sinv = (f32)sin(lbl_1_rodata_19B68 * angle);
    *(f32*)(arg1 + 0) = cosv;
    *(f32*)(arg1 + 0x10) = vec[0] * sinv;
    *(f32*)(arg1 + 0x14) = vec[1] * sinv;
    *(f32*)(arg1 + 0x18) = vec[2] * sinv;
    *(f32*)(arg1 + 0x1C) = ambient;
    return arg0;
}
