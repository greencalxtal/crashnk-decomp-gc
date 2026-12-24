// main_rel unit .text 0x43154-0x434A4
#include "global.h"

// Menu screen: vtable pointer at +4.
struct Screen {
    void* unk0;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20(s32 a);
    virtual void v24();
    virtual void v28(s32 a);
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80(void* item);
};

extern "C" {
extern void* lbl_1_bss_730[];
void* fn_1_136A10(void* a, s32 b);
Screen* fn_1_144BDC(void* a, const char* name);
void fn_1_46078(Screen* screen, s32 id, void* callback, void* data);
void* fn_1_F710(void* a, s32 b);
void fn_1_FB0C(void* item, void* text);
void fn_1_E528(s32 state, void* stream);
void* fn_1_4C084(const char* msg);
void* fn_1_4B4AC(const char* a, s32 b);
void* fn_1_4B37C(const char* a, s32 b);
s32 fn_8003D81C(const void* a, const void* b);
extern char lbl_1_data_5830[];
extern char lbl_1_data_59F4[];
extern void* lbl_1_bss_28B0[];
extern void* lbl_1_bss_34B8[];
void* fn_1_9F9C(const char* dict, const char* key);
void fn_1_E4A4(void);
void* fn_1_4ABD0(void);
void fn_1_4ABF0(void* p);
void fn_1_E480(void* p);
int fn_1_434A4(void);

s32 fn_1_43154(void) {
    char* base = lbl_1_data_5830;
    void* key = fn_1_9F9C(base + 0x180, base + 0x18C);
    if (fn_8003D81C(fn_1_4B4AC(base + 0x170, 0), key) == 0) {
        fn_1_E528(2, 0);
    } else {
        key = fn_1_9F9C(base + 0x180, base + 0x1A0);
        if (fn_8003D81C(fn_1_4B4AC(base + 0x170, 0), key) == 0) {
            fn_1_E528(3, 0);
        } else {
            fn_1_E528(0, 0);
        }
    }
    return 1;
}

s32 fn_1_43348(void* screen, void* data, s32 choice);

s32 fn_1_43210(void) {
    char* base = lbl_1_data_5830;
    fn_1_E4A4();
    void* data = fn_1_4ABD0();
    void* msg = fn_1_4C084(base + 0x1BC);
    s32 flag = fn_8003D81C(fn_1_4B4AC(base + 0x1B0, 0), msg) == 0;
    Screen* screen = fn_1_144BDC(fn_1_136A10(*(void**)((char*)lbl_1_bss_730[0] + 0x54), 0), base + 0x1C4);
    screen->v20(0);
    screen->v28(1);
    void* item = fn_1_F710(fn_1_136A10(*(void**)((char*)lbl_1_bss_730[0] + 0x54), 0), flag);
    fn_1_FB0C(item, fn_1_4B37C(base + 0x1C8, 0));
    *(void**)((char*)item + 0x18) = data;
    screen->v80(item);
    fn_1_46078(screen, 6, (void*)fn_1_43348, data);
    return 1;
}

s32 fn_1_43348(void* screen, void* data, s32 choice) {
    if (choice == 0) {
        // retail leaves data in r4 as the second argument
        fn_1_E528(1, data);
    } else {
        fn_1_4ABF0(data);
        fn_1_E528(0, 0);
    }
    return 1;
}

s32 fn_1_43390(void) {
    s32 kind = *(s32*)((char*)lbl_1_bss_28B0[0] + 0x184);
    fn_1_E480(lbl_1_bss_34B8[0]);
    Screen* screen = fn_1_144BDC(fn_1_136A10(*(void**)((char*)lbl_1_bss_730[0] + 0x54), 0), lbl_1_data_59F4);
    screen->v20(0);
    screen->v28(1);
    void* item = fn_1_F710(fn_1_136A10(*(void**)((char*)lbl_1_bss_730[0] + 0x54), 0), kind == 7);
    fn_1_FB0C(item, *(void**)((char*)lbl_1_bss_28B0[0] + 0x17C));
    screen->v80(item);
    fn_1_46078(screen, 7, (void*)fn_1_434A4, 0);
    return 1;
}
}
