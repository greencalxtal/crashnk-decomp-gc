// main_rel unit .text 0x486F0-0x4891C

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define NULL 0

// Menu widgets: the value is stored, then the widget is queued for refresh
// (fn_1_9550 is Queue16::push).
extern "C" void fn_1_9550(void* queue, void* item);

struct Toggle {
    u8 unk0[4];
    u8 on;       // 0x04
    u8 value;    // 0x05
    u8 unk6[2];
    void* queue;  // 0x08
    void set(u8 v) {
        value = v;
        fn_1_9550(queue, this);
    }
};

struct Number {
    u8 unk0[8];
    s32 value;    // 0x08
    s32 unkC;
    void* queue;  // 0x10
    void set(s32 v) {
        value = v;
        fn_1_9550(queue, this);
    }
};

#define AT(p, T, off) (*(T*)((u8*)(p) + (off)))

extern "C" u8 lbl_1_data_9210[];
extern "C" u8 lbl_1_data_9604[];
extern "C" char lbl_1_bss_FA68[];
extern "C" u8* lbl_1_bss_4FD8C;
extern "C" u8* lbl_1_bss_28B0;
extern "C" u8* lbl_1_bss_B834;
extern "C" u8* lbl_1_bss_8904;
extern "C" u8* lbl_1_bss_950[];
extern "C" u8* lbl_1_bss_27C0[];

extern "C" s32 fn_1_38ABC(void* obj);
extern "C" void fn_1_396DC(void* obj);
extern "C" void fn_1_50D8(void* self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" void fn_1_43C0C(s32 a);
extern "C" void fn_1_13A368(char* dst, const char* src, s32 size);
extern "C" void fn_1_38AE8(void* obj, const char* name);

extern "C" s32 fn_1_486F0(s32 arg) {
    u8* data = lbl_1_data_9210;
    if (AT(lbl_1_bss_4FD8C, s32, 4) != 0) {
        return 0;
    }
    u8* obj = lbl_1_bss_B834;
    u8* menu = lbl_1_bss_28B0;
    if (fn_1_38ABC(obj) != 4) {
        return 0;
    }
    s32 handle = AT(obj, s32, 0xF0);
    if (handle == 0) {
        fn_1_396DC(obj);
        return 0;
    }
    if (menu[0x80]) {
        if (lbl_1_bss_950[0][0x369]) {
            fn_1_50D8(lbl_1_bss_950[0], handle, AT(lbl_1_bss_8904, s32, 0x1C),
                      AT(menu, s32, 0xA0), AT(menu, s32, 0xA4), AT(menu, s32, 0x9C),
                      lbl_1_bss_FA68[0] != 0, 0);
        }
        if (!lbl_1_bss_27C0[0][0x13C]) {
            fn_1_43C0C(arg);
            AT(lbl_1_bss_27C0[0], Toggle, 0x138).set(data[0x6B7]);
        }
        if (!menu[0x260]) {
            return 0;
        }
    }
    if (lbl_1_bss_950[0][0x369] && AT(menu, s32, 0x180) != 7) {
        AT(menu, Toggle, 0x88).set(data[0x6B8]);
    } else {
        AT(menu, Toggle, 0x88).set(data[0x6B9]);
    }
    AT(menu, Number, 0x5C).set(AT(data, s32, 0x6BC));
    return 0;
}

extern "C" void fn_1_4889C(u8* src) {
    fn_1_13A368(lbl_1_bss_FA68, (const char*)src, 0x10);
}

extern "C" s32 fn_1_488CC(void) {
    lbl_1_bss_FA68[0] = 0;
    return 0;
}

extern "C" s32 fn_1_488E4(void) {
    fn_1_38AE8(lbl_1_bss_B834, (const char*)lbl_1_data_9604);
    return 0;
}
