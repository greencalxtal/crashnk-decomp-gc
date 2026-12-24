// main_rel unit .text 0x3EC18-0x3F348
// Front end: options display bars, save-file caption and the start of a movie/level screen.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern "C" {
extern u8* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_2049C;
extern u8* lbl_1_bss_730;
extern u8* lbl_1_bss_950;
extern u8* lbl_1_bss_84C0;
extern u8* lbl_1_bss_4C070;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_bss_C510[];
extern u8 lbl_1_bss_C5C8[];
extern char lbl_1_data_4248[];
extern char lbl_1_data_4E78[];
extern char lbl_1_data_4E88[];

void* fn_1_83628(void* arg0);
void* fn_1_1A2B38(void* name);
char* fn_1_4C084(void* msg);
int strcmp(const char* a, const char* b);
char* strncpy(char* dst, const char* src, unsigned long n);
void* fn_1_99E88(void* a, void* b);
void fn_1_13A2DC(void* buf, s32 n, const char* fmt, ...);
void* fn_1_9F9C(void* a, void* b);
void fn_1_4B730(void* msg, void* str);
s32 fn_1_3888(void* a);
u8 fn_1_801A8(void* self);
void fn_1_4BA9C(void* obj, s32 flag);
void fn_1_3F080(void);
char* fn_1_8937C(void* self, s32 idx);
void fn_1_13A368(char* dst, const char* src, int size);
void fn_1_13A40C(void* a, void* b, s32 c);
void fn_1_870B0(void* self);
void fn_1_1B9ACC(void* arg);
void* fn_1_831A8(void* obj);
void* fn_1_1C4D6C(void);
void fn_1_1BBC64(void* self, void* fn, s32 arg);
s32 fn_1_209B0(void* list);
void fn_1_20910(void* list, s32 arg);
void fn_1_1039C8(void* mgr);
s32 fn_1_1031B8(void* mgr, char* name, void* pos, s32 a, s32 b, f32 f1, f32 f2);
void fn_1_104958(void* self);
}

// lbl_1_data_4248: message descriptors, name tables and strings of these screens.
#define DATA(off) (data + (off))

static inline void setBar(s32 bar, f32 value, f32 max) {
    char* data = lbl_1_data_4248;
    s32 n = (s32)(8.0f * (value / max));
    char name[4];
    if (n < 0)
        n = 0;
    s32 i;
    for (i = 0; i < n; i++) {
        fn_1_13A2DC(name, 4, DATA(0xB4C), bar, i + 1);
        fn_1_4B730(name, fn_1_9F9C(DATA(0x9D0), DATA(0x9DC)));
    }
    for (; i < 8; i++) {
        fn_1_13A2DC(name, 4, DATA(0xB4C), bar, i + 1);
        fn_1_4B730(name, fn_1_9F9C(DATA(0x9D0), DATA(0x9E0)));
    }
}

extern "C" s32 fn_1_3EC18(void) {
    char* data = lbl_1_data_4248;
    const char* name = (const char*)fn_1_1A2B38(fn_1_83628(lbl_1_bss_1ED2C));
    u8 found = 0;
    s32 row;
    s32 col;
    for (row = 0; row < 2; row++) {
        void** msgs = (void**)DATA(0x518) + row * 6;
        for (col = 0; col < 3; col++) {
            if (strcmp(fn_1_4C084(msgs[col]), name) == 0) {
                found = 1;
                break;
            }
        }
        if (found)
            break;
    }
    if (row < 0)
        row = 1;
    if (row >= 2)
        row = 0;
    if (col < 0)
        col = 2;
    if (col >= 3)
        col = 0;

    f32* stats = (f32*)fn_1_99E88(lbl_1_bss_2049C, ((void**)DATA(0x57C))[row * 3 + col]);
    setBar(1, stats[0], stats[3]);
    setBar(2, stats[1], stats[3]);
    setBar(3, stats[2], stats[3]);

    fn_1_4B730(DATA(0xB54), fn_1_1A2B38(((void**)DATA(0x518))[row * 6 + col]));
    fn_1_4B730(DATA(0xB6C), fn_1_9F9C(DATA(0x9D0), ((void**)DATA(0x518))[row * 6 + col + 3]));
    fn_1_4B730(DATA(0xB80), fn_1_9F9C(DATA(0x9D0), ((void**)DATA(0x570))[col]));
    return 1;
}

extern "C" u8* fn_1_3EFB8(void) {
    fn_1_13A2DC(lbl_1_bss_C5C8, 0x40, lbl_1_data_4E78, fn_1_3888(lbl_1_bss_730));
    return lbl_1_bss_C5C8;
}

extern "C" s32 fn_1_3F00C(void) {
    s32 flag = 0;
    u8* obj = *(u8**)(lbl_1_bss_1ED2C + 0x38);
    if (fn_1_801A8(lbl_1_bss_1ED2C) || *(s32*)(obj + 0x48) > 0)
        flag = 1;
    fn_1_4BA9C(lbl_1_data_4E88, flag);
    fn_1_3F080();
    return 0;
}

// Writes the caption of the current save entry (FMV entries show their count).
extern "C" void fn_1_3F080(void) {
    char* data = lbl_1_data_4248;
    u8* obj = *(u8**)(lbl_1_bss_1ED2C + 0x38);
    if (*(s32*)(obj + 0x48) != 0) {
        lbl_1_bss_C510[0] = 0;
        char* src = fn_1_8937C(obj, 0);
        char name[0x60];
        fn_1_13A368(name, DATA(0xC50), 0x60);
        fn_1_13A40C(name, src, 0x60);
        s32 count;
        if (src[0] == 'F' && src[1] == 'M' && src[2] == 'V' && (count = *(s32*)(obj + 0x2914)) > 1)
            fn_1_13A2DC(lbl_1_bss_C510, 0x80, DATA(0xC58), fn_1_4C084(name), count);
        else
            fn_1_13A2DC(lbl_1_bss_C510, 0x80, DATA(0xC64), fn_1_4C084(name));
        fn_1_4B730(DATA(0xC68), lbl_1_bss_C510);
        fn_1_870B0(obj);
    } else {
        fn_1_4B730(DATA(0xC68), fn_1_4C084(DATA(0xC74)));
    }
}

struct Pair {
    s32 a;
    s32 b;
};

extern "C" void fn_1_3F1C4(u8* self, char* msg, void* fn, u8 flag) {
    char* data = lbl_1_data_4248;
    Pair pair = *(Pair*)(lbl_1_bss_4C070 + 0x2C);
    fn_1_1B9ACC(&pair);
    strncpy((char*)self + 0x630, msg, 0x40);
    fn_1_4B730(DATA(0xBF4), fn_1_1A2B38(msg));
    self[8] = flag;
    if (lbl_1_bss_950[0x369] == 0)
        (*(u8**)(lbl_1_bss_84C0 + 4))[0x3C] = 1;
    fn_1_4B730(DATA(0xB60), fn_1_1A2B38(fn_1_831A8(lbl_1_bss_1ED2C)));
    fn_1_1BBC64(fn_1_1C4D6C(), fn, 0);
    if (fn_1_209B0(lbl_1_bss_7178) != 2)
        *(s32*)(self + 0x670) = fn_1_209B0(lbl_1_bss_7178);
    fn_1_20910(lbl_1_bss_7178, 2);
    fn_1_1039C8(lbl_1_bss_43CDC);
    fn_1_1031B8(lbl_1_bss_43CDC, DATA(0xC80), 0, 0, 0, 0.0f, 1.0f);
    fn_1_104958(lbl_1_bss_43CDC);
}
