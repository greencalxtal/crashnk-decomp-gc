// main_rel unit .text 0x3AF54-0x3B61C
// Front end: handlers of the options screen (volumes, language, subtitles), registered by fn_1_3AE2C.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

struct LangSetting {
    u8 flag;        // 0x00
    u8 pad1[3];
    s32 sel;        // 0x04
};

struct Settings {
    u8 pad0[4];
    f32 volume[3];          // 0x04
    LangSetting lang[4];    // 0x10
    u8 pad30[0x38];
    u8 dirty;               // 0x68
};

// lbl_1_data_3FE8: message descriptors and strings of this screen.
#define MSG(off) ((void*)(lbl_1_data_3FE8 + (off)))
#define NAMES ((char**)(lbl_1_data_3FE8 + 0xE4))
#define SAVED_VOLUME(i) (((f32*)(lbl_1_data_3FE8 + 0xBC))[i])
#define SAVED_FLAG (*(u8*)(lbl_1_data_3FE8 + 0xC8))

extern "C" {
extern u8* lbl_1_bss_11FC8;
extern void* lbl_1_bss_12464;
extern Settings* lbl_1_bss_1E11C;
extern char* lbl_1_bss_1ED2C;
extern u8* lbl_1_bss_28B0;
extern void* lbl_1_bss_730;
extern s32 lbl_1_bss_BE90;
extern u8 lbl_1_bss_BE94[];
extern char lbl_1_data_3FE8[];
extern u8 lbl_1_data_4227;
extern char lbl_1_data_4228[];
extern char lbl_1_data_4238[];

s32 fn_1_4B37C(void* a, s32 b);
char* fn_1_4B4AC(void* a, s32 b);
u8 fn_1_4B5BC(void* a, s32 b);
void fn_1_4B730(void* msg, void* str);
void fn_1_4B8D4(void* msg, s32 a);
void fn_1_4BA9C(void* obj, s32 flag);
void fn_1_4BC60(void* a, s32 b);
char* fn_1_4C084(void* msg);
void fn_1_4CC70(void* obj, s32 a);
void* fn_1_9F9C(void* a, void* b);
s32 fn_8003D81C(void* a, void* b);
int strcmp(const char* a, const char* b);
char* strcpy(char* dst, const char* src);
void fn_1_7D0D4(Settings* s);
void fn_1_9550(void* a, void* b);
s32 fn_1_3888(void* a);
void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
}

static inline s32 menuIndex(const char* value) {
    if (strcmp(value, fn_1_4C084(MSG(0x198))) == 0)
        return 0;
    if (strcmp(value, fn_1_4C084(MSG(0x1A0))) == 0)
        return 1;
    if (strcmp(value, fn_1_4C084(MSG(0x1A8))) == 0)
        return 2;
    if (strcmp(value, fn_1_4C084(MSG(0x1B0))) == 0)
        return 3;
    return 0;
}

extern "C" s32 fn_1_3AF54(void) {
    u8* p = lbl_1_bss_11FC8;
    p[5] = 1;
    p[4] = 0;
    return 1;
}

extern "C" s32 fn_1_3AF74(void) {
    lbl_1_bss_11FC8[5] = 0;
    return 1;
}

// Stores the widget values into the settings of the selected player.
extern "C" s32 fn_1_3AF90(void) {
    Settings* s = lbl_1_bss_1E11C;
    s->volume[0] = fn_1_4B37C(MSG(0x1B8), 0) / 10.0f;
    s->dirty = 1;
    s->volume[1] = fn_1_4B37C(MSG(0x1C0), 0) / 10.0f;
    s->dirty = 1;
    s->volume[2] = fn_1_4B37C(MSG(0x1CC), 0) / 10.0f;
    s->dirty = 1;
    s32 player = menuIndex(fn_1_4B4AC(MSG(0x1D8), 0));
    char* value = fn_1_4B4AC(MSG(0x1E0), 0);
    s32 sel;
    for (sel = 0; sel < 3; sel++) {
        if (fn_8003D81C(value, fn_1_9F9C(MSG(0x18C), NAMES[sel])) == 0)
            break;
    }
    if (sel == 3)
        sel = 0;
    s->lang[player].sel = sel;
    s->dirty = 1;
    s->lang[player].flag = fn_1_4B5BC(MSG(0x1F0), 0);
    s->dirty = 1;
    fn_1_7D0D4(s);
    return 1;
}

// Loads the settings of the selected player into the widgets and remembers them.
extern "C" s32 fn_1_3B1E4(void) {
    Settings* s = lbl_1_bss_1E11C;
    s32 player = menuIndex(fn_1_4B4AC(MSG(0x1D8), 0));
    SAVED_VOLUME(0) = s->volume[0];
    SAVED_VOLUME(1) = s->volume[1];
    SAVED_VOLUME(2) = s->volume[2];
    lbl_1_bss_BE90 = s->lang[player].sel;
    SAVED_FLAG = s->lang[player].flag;
    fn_1_4B8D4(MSG(0x1B8), (s32)(10.0f * s->volume[0]));
    fn_1_4B8D4(MSG(0x1C0), (s32)(10.0f * SAVED_VOLUME(1)));
    fn_1_4B8D4(MSG(0x1CC), (s32)(10.0f * SAVED_VOLUME(2)));
    fn_1_4B730(MSG(0x1E0), fn_1_9F9C(MSG(0x18C), NAMES[lbl_1_bss_BE90]));
    fn_1_4BC60(MSG(0x1F0), SAVED_FLAG);
    void* str;
    if (SAVED_FLAG != 0)
        str = fn_1_9F9C(MSG(0x18C), MSG(0x1FC));
    else
        str = fn_1_9F9C(MSG(0x18C), MSG(0x210));
    fn_1_4B730(MSG(0x224), str);
    return 1;
}

// Enables the apply widget when the settings differ from the loaded ones.
extern "C" s32 fn_1_3B3D8(void) {
    Settings* s = lbl_1_bss_1E11C;
    s32 player = menuIndex(fn_1_4B4AC(MSG(0x1D8), 0));
    if (SAVED_VOLUME(0) != s->volume[0] || SAVED_VOLUME(1) != s->volume[1] ||
        SAVED_VOLUME(2) != s->volume[2] || lbl_1_bss_BE90 != s->lang[player].sel ||
        SAVED_FLAG != s->lang[player].flag)
        fn_1_4BA9C(MSG(0x230), 1);
    else
        fn_1_4BA9C(MSG(0x230), 0);
    return 0;
}

extern "C" s32 fn_1_3B538(void) {
    fn_1_4CC70(lbl_1_bss_12464, 5);
    u8 value = lbl_1_data_4227;
    u8* p = lbl_1_bss_28B0 + 0x70;
    p[5] = value;
    fn_1_9550(*(void**)(p + 8), p);
    return 1;
}

extern "C" s32 fn_1_3B590(void) {
    strcpy(lbl_1_bss_1ED2C + 0x1B4, lbl_1_data_4228);
    return 1;
}

extern "C" u8* fn_1_3B5C8(void) {
    fn_1_13A2DC(lbl_1_bss_BE94, 0x40, lbl_1_data_4238, fn_1_3888(lbl_1_bss_730));
    return lbl_1_bss_BE94;
}
