// main_rel unit .text 0x418B8-0x42308: front-end save slot menu callbacks.
// Offsets, calls and data references were read from the retail disassembly.

typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
// VT: object vtable at +4; VT0: vtable at +0
#define VT(o, off) (*(void**)(*(u8**)((u8*)(o) + 4) + (off)))
#define VT0(o, off) (*(void**)(*(u8**)(o) + (off)))

extern "C" {
    extern u8 lbl_1_data_2034[];
    void* fn_1_136A10(void* a, s32 b);
    void* fn_1_144BDC(void* a, const char* name);
    void fn_1_46078(void* screen, s32 id, void* callback, void* data);

    extern void* lbl_1_bss_730;
    extern void* lbl_1_bss_1ED2C;
    extern void* lbl_1_bss_28B0;
    extern void* lbl_1_bss_4FD8C;
    extern void* lbl_1_bss_4F1B0;
    extern u8 lbl_1_bss_D7F0[];
    extern u8 lbl_1_bss_D9B0;
    extern char lbl_1_data_5300[];
    extern char lbl_1_data_5480[];
    extern char lbl_1_data_548C[];
    extern char lbl_1_data_5498[];
    extern char lbl_1_data_54A4[];
    extern char lbl_1_data_5564[];
    extern char lbl_1_data_5568[];
    extern char lbl_1_data_557C[];
    extern u8 lbl_1_data_55C0[];

    char* fn_1_4B4AC(char* name, s32 b);
    s32 fn_1_4B37C(char* name, s32 b);
    char* fn_1_4C084(char* msg);
    int strcmp(const char* a, const char* b);
    char* strcpy(char*, const char*);
    int sprintf(char*, const char*, ...);
    void fn_1_831D8(void* a, const char* b, s32 c);
    void fn_1_831B0(void* a, const char* b);
    void fn_1_1CABAC(void* a);
    void fn_1_1C601C(void* a, s32 b);
    void fn_1_1C6160(void* a);
    void fn_1_1C68CC(void* a, s32 b);
    void fn_1_8182C(void* a);
    const char* fn_1_83138(void* a);
    const char* fn_1_83140(void* a);
    s32 fn_1_83148(void* a, void* b, void* c, void* d, void* e);
    void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
    void fn_1_4B730(void* msg, void* str);
    void* fn_1_1A2B38(char* name);
    void* fn_1_9F9C(void* a, void* b);
    void fn_1_81660(void* a, s32 b);
    void fn_1_87878(void* a);
    void fn_1_4B8D4(void* msg, void* a);
    void fn_1_81790(void* a);
    s32 fn_1_42378(void* a, s32 b, s32 sel);
    s32 fn_1_41BD0(void* self, s32 arg1, s32 sel);
    s32 fn_1_420D0(void* a, s32 b, s32 sel);
}

static void* open_screen(const char* name)
{
    void* screen = fn_1_144BDC(fn_1_136A10(P(lbl_1_bss_730, 0x54), 0), name);
    ((void (*)(void*, s32))VT(screen, 0x20))(screen, 0);
    ((void (*)(void*, s32))VT(screen, 0x28))(screen, 1);
    return screen;
}

static void set_widget(void* screen, void* obj)
{
    ((void (*)(void*, void*))VT(screen, 0x80))(screen, obj);
}

// widget of size 0x20, base vtable lbl_1_data_2034
static void* new_slot_widget(s32 slot)
{
    void* pool = fn_1_136A10(P(lbl_1_bss_730, 0x54), 0);
    void* obj = ((void* (*)(void*, s32))VT0(pool, 0x1C))(pool, 0x20);
    if (obj != 0) {
        P(obj, 0) = pool;
        P(obj, 4) = lbl_1_data_2034;
        B(obj, 8) = 0;
        W(obj, 0xC) = 4;
        W(obj, 0x10) = 0;
        P(obj, 4) = lbl_1_data_55C0;
        B(obj, 0x1C) = 0;
        S(obj, 0x10) = slot;
        W(obj, 0x14) = 0;
    }
    return obj;
}

static void show(char* name, char* key)
{
    fn_1_4B730(name, fn_1_1A2B38(key));
}

extern "C" s32 fn_1_418B8(void)
{
    char* s = fn_1_4B4AC(lbl_1_data_5480, 0);
    fn_1_831D8(lbl_1_bss_1ED2C, s, 1);
    return 1;
}

extern "C" s32 fn_1_41900(void)
{
    fn_1_1CABAC(lbl_1_bss_4FD8C);
    char* s = fn_1_4B4AC(lbl_1_data_548C, 0);
    if (strcmp(s, fn_1_4C084(lbl_1_data_5498)) == 0) {
        fn_1_1C601C(lbl_1_bss_4F1B0, 1);
    } else {
        fn_1_1C601C(lbl_1_bss_4F1B0, 2);
    }
    fn_1_8182C(lbl_1_bss_1ED2C);
    return 0;
}

extern "C" s32 fn_1_419AC(void)
{
    fn_1_1CABAC(lbl_1_bss_4FD8C);
    fn_1_1C601C(lbl_1_bss_4F1B0, 0);
    return 0;
}

extern "C" s32 fn_1_419F0(void)
{
    switch (fn_1_4B37C(lbl_1_data_54A4, 0)) {
    case 1:
        fn_1_1CABAC(lbl_1_bss_4FD8C);
        fn_1_1C6160(lbl_1_bss_4F1B0);
        break;
    case 2:
        break;
    }
    return 0;
}

extern "C" s32 fn_1_41A58(void)
{
    fn_1_831B0(lbl_1_bss_1ED2C, fn_1_4B4AC(lbl_1_data_548C, 0));
    char* s = fn_1_4B4AC(lbl_1_data_5480, 0);
    fn_1_831D8(lbl_1_bss_1ED2C, s, 0);
    return 0;
}

extern "C" s32 fn_1_41AC4(void)
{
    char* s = fn_1_4B4AC(lbl_1_data_548C, 0);
    if (strcmp(s, fn_1_4C084(lbl_1_data_5498)) == 0) {
        fn_1_1C68CC(lbl_1_bss_4F1B0, 1);
    } else {
        fn_1_1C68CC(lbl_1_bss_4F1B0, 2);
    }
    return 0;
}

extern "C" s32 fn_1_41B50(void)
{
    lbl_1_bss_D9B0 = 1;
    fn_1_41BD0(0, 0, 1);
    return 1;
}

extern "C" s32 fn_1_41B90(void)
{
    lbl_1_bss_D9B0 = 0;
    fn_1_41BD0(0, 0, 1);
    return 1;
}

extern "C" s32 fn_1_41BD0(void* self, s32 arg1, s32 sel)
{
    char* data = lbl_1_data_5300;
    s32 slot;
    if (self != 0) {
        slot = S(self, 0x10);
        char* e = (char*)lbl_1_bss_D7F0 + slot * 0x70;
        switch (sel) {
        case 0: {
            char name[0x20];
            strcpy(e, fn_1_83138(lbl_1_bss_1ED2C));
            fn_1_83148(lbl_1_bss_1ED2C, e + 0x40, e + 0x4C, e + 0x58, e + 0x64);
            fn_1_13A2DC(e + 0x44, 8, data + 0x1B0, W(e, 0x40));
            fn_1_13A2DC(e + 0x50, 8, data + 0x1B0, W(e, 0x4C));
            fn_1_13A2DC(e + 0x5C, 8, data + 0x1B0, W(e, 0x58));
            fn_1_13A2DC(e + 0x68, 8, data + 0x1B0, W(e, 0x64));
            strcpy(e + 0x20, fn_1_83140(lbl_1_bss_1ED2C));
            sprintf(name, data + 0x1B4, slot + 1);
            fn_1_4B730(name, e);
            fn_1_13A2DC(name, 0x20, data + 0x1C4, slot + 1);
            show(name, e + 0x44);
            fn_1_13A2DC(name, 0x20, data + 0x1D8, slot + 1);
            show(name, e + 0x50);
            fn_1_13A2DC(name, 0x20, data + 0x1EC, slot + 1);
            show(name, e + 0x5C);
            fn_1_13A2DC(name, 0x20, data + 0x200, slot + 1);
            show(name, e + 0x68);
            fn_1_13A2DC(name, 0x20, data + 0x218, slot + 1);
            show(name, e + 0x20);
            break;
        }
        case 4: {
            char name[0x20];
            fn_1_13A2DC(name, 0x20, data + 0x1B4, slot + 1);
            fn_1_4B730(name, fn_1_9F9C(data + 0x22C, data + 0x238));
            break;
        }
        default:
            show(data + 0x24C, data + 0x254);
            return 1;
        }
        slot++;
        if (slot >= 4) {
            show(data + 0x24C, data + 0x25C);
            return 1;
        }
    } else {
        slot = 0;
    }
    void* screen = open_screen(data + 0x264);
    void* obj = new_slot_widget(slot);
    B(obj, 0x1C) = 1;
    set_widget(screen, obj);
    s32 id = 4;
    if (lbl_1_bss_D9B0 != 0) {
        id = 5;
    }
    fn_1_46078(screen, id, (void*)fn_1_41BD0, 0);
    return 0;
}

extern "C" s32 fn_1_41F80(void)
{
    fn_1_8182C(lbl_1_bss_1ED2C);
    s32 slot = (s8)fn_1_4B4AC(lbl_1_data_5568, 0)[9] - '1';
    void* screen = open_screen(lbl_1_data_5564);
    set_widget(screen, new_slot_widget(slot));
    fn_1_46078(screen, 2, (void*)fn_1_420D0, 0);
    return 1;
}

extern "C" s32 fn_1_420D0(void* a, s32 b, s32 sel)
{
    char* data = lbl_1_data_5300;
    if (sel == 0) {
        fn_1_81660(lbl_1_bss_1ED2C, 1);
        fn_1_87878(P(lbl_1_bss_1ED2C, 0x38));
        if (S(lbl_1_bss_28B0, 0x60) == 3) {
            fn_1_4B8D4(data + 0x274, P(lbl_1_bss_1ED2C, 0xAC));
        } else {
            fn_1_81790(lbl_1_bss_1ED2C);
            show(data + 0x24C, data + 0x25C);
        }
        show(data + 0x24C, data + 0x25C);
    } else {
        fn_1_81660(lbl_1_bss_1ED2C, 0);
        show(data + 0x24C, data + 0x254);
    }
    return 1;
}

extern "C" s32 fn_1_421C8(void)
{
    void* screen = open_screen(lbl_1_data_5564);
    s32 slot = (s8)fn_1_4B4AC(lbl_1_data_557C, 0)[9] - '1';
    set_widget(screen, new_slot_widget(slot));
    fn_1_46078(screen, 3, (void*)fn_1_42378, 0);
    return 1;
}
