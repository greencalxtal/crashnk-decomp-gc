// main_rel unit .text 0x3F580-0x3FA34
// Front end: handlers of the 3F378 screen (language cycling, fades, confirm popup).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Screen {
    void* mgr;  // 0x00
    u8 flag;    // 0x04
    u8 pad[3];
    f32 delay;  // 0x08
    f32 time;   // 0x0C
};

class Ctrl {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(); // 0x2C
};

extern "C" {
extern u8* lbl_1_bss_28B0;
extern u8* lbl_1_bss_4604;
extern u8* lbl_1_bss_4FD8C;
extern u8* lbl_1_bss_730;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_43CDC;
extern Screen* lbl_1_bss_CBF0;
extern char lbl_1_bss_CBF4[];
extern s32 lbl_1_data_1B38;
extern char lbl_1_data_4ED8[];
extern char lbl_1_data_5000[];
extern char lbl_1_data_5010[];
extern char lbl_1_data_5024[];
extern char lbl_1_data_5040[];
extern char lbl_1_data_5048[];
extern const f32 lbl_1_rodata_14350;
extern const f32 lbl_1_rodata_14358;
extern const f32 lbl_1_rodata_14368;
extern const f32 lbl_1_rodata_1436C;

void* fn_1_1C4D6C(void);
void fn_1_1BC1E8(void* obj);
void fn_1_4BE9C(void* a, void* b, s32 c);
char* fn_1_4B4AC(void* a, s32 b);
s32 fn_1_3888(void* a);
s32 fn_8003D81C(void* a, void* b);
void fn_1_13A2DC(void* buf, s32 n, const char* fmt, ...);
void* fn_1_A04C(void* arg0);
void fn_1_A094(void* arg0);
void fn_1_901C(void* item, void* (*a)(void*), void (*b)(void*), void* c, void* d);
void fn_1_1028E8(void* self);
void fn_1_9550(void* a, void* b);
void fn_80166B74(void* a, void* b);
Ctrl* fn_1_208DC(void* list, s32 index);
void* fn_1_1A2B38(void* name);
void fn_1_4B730(void* msg, void* str);
void fn_1_4B8D4(void* msg, s32 a);
void fn_1_AD22C(void* obj);
void fn_1_121E4(void* obj, s32 v);
void fn_1_138D9C(u32 arg);
}

#define VIEW (*(u8**)(lbl_1_bss_4604 + 8))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern "C" s32 fn_1_3F580(void) {
    if (*(s32*)(lbl_1_bss_4FD8C + 4) != 0)
        return 0;
    if (lbl_1_bss_CBF0->flag != 0)
        return 0;
    lbl_1_bss_CBF0->flag = 1;
    lbl_1_bss_CBF0->delay = 30.0f;
    fn_1_4BE9C(lbl_1_data_5000, lbl_1_data_5010, *(s32*)(lbl_1_bss_730 + 0xA70));
    return 1;
}

extern "C" void fn_1_3F620(void* a) {
    if (lbl_1_bss_28B0[0x74] == 0)
        fn_1_1BC1E8(fn_1_1C4D6C());
}

// Selects the entry matching the widget value, then opens the confirm popup.
extern "C" void fn_1_3F65C(void) {
    char* data = lbl_1_data_4ED8;
    *(f32*)(VIEW + 0x1C) = 1.0f;
    char* value = fn_1_4B4AC(data + 0x14C, 0);
    s32 i;
    for (i = 0; i < 6; i++) {
        *(s32*)(lbl_1_bss_730 + 0xA70) = i;
        if (fn_8003D81C(value, (void*)fn_1_3888(lbl_1_bss_730)) == 0)
            break;
    }
    if (i == 6)
        *(s32*)(lbl_1_bss_730 + 0xA70) = 0;
    fn_1_13A2DC(lbl_1_bss_CBF4, 0x40, data + 0x158, fn_1_3888(lbl_1_bss_730));
    lbl_1_data_1B38 = 2;
    fn_1_901C(lbl_1_bss_CBF4, fn_1_A04C, fn_1_A094, 0, 0);
    fn_1_1028E8(lbl_1_bss_43CDC);
    *(s32*)(lbl_1_bss_28B0 + 0x64) = *(s32*)(data + 0x148);
    fn_1_9550(*(void**)(lbl_1_bss_28B0 + 0x6C), lbl_1_bss_28B0 + 0x5C);
    u8* view = *(u8**)VIEW;
    fn_80166B74(view, *(void**)(view + 0x2C));
}

extern "C" s32 fn_1_3F7C0(void) {
    for (s32 i = 0; i < 4; i++)
        fn_1_208DC(lbl_1_bss_7178, i)->v2C();
    fn_1_4B730(lbl_1_data_5048, fn_1_1A2B38(lbl_1_data_5040));
    return 0;
}

extern "C" s32 fn_1_3F840(void) {
    *(s32*)(lbl_1_bss_730 + 0xA70) = 0;
    fn_1_4B8D4(lbl_1_data_5048, 0);
    fn_1_4B730(lbl_1_data_5024, (void*)fn_1_3888(lbl_1_bss_730));
    return 0;
}

// Fades the view out over 19 frames.
extern "C" s32 fn_1_3F8A0(void) {
    for (s32 i = 18; i >= 0; i--) {
        *(f32*)(VIEW + 0x1C) = (f32)i / 18.0f;
        fn_1_AD22C(VIEW);
        fn_1_121E4(lbl_1_bss_4604, 1);
        fn_1_138D9C(15);
    }
    return 0;
}

extern "C" s32 fn_1_3F960(void) {
    if (lbl_1_bss_CBF0 != 0) {
        lbl_1_bss_CBF0->time = 0.0f;
        *(f32*)(VIEW + 0x1C) = 0.0f;
    }
    return 0;
}

extern "C" s32 fn_1_3F998(void) {
    f32 v = lbl_1_bss_CBF0->time - lbl_1_rodata_14368;
    f32 top = lbl_1_rodata_14358;
    if (v < top)
        top = v;
    f32 alpha = top > lbl_1_rodata_14350 ? MIN(v, lbl_1_rodata_14358) : lbl_1_rodata_14350;
    *(f32*)(VIEW + 0x1C) = alpha;
    lbl_1_bss_CBF0->time += lbl_1_rodata_1436C;
    return 0;
}
