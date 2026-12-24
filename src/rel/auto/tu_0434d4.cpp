// main_rel unit .text 0x434D4-0x43B50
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
struct Record {
    u8 isNew;
    s32 who;
    s32 time;
};

extern char lbl_1_data_5830[];
extern s32 lbl_1_data_58EC[];
extern char lbl_1_data_5A00[];
extern void* lbl_1_bss_34B8[];
extern char lbl_1_bss_DE98[];
extern Record lbl_1_bss_E448[];
u8 fn_1_E414(void* p);
void fn_1_4BA9C(const char* obj, s32 flag);
void fn_1_4BC60(const char* a, s32 b);
void fn_1_4B730(const char* msg, void* str);
void fn_1_4C128(void* msg);
void* fn_1_9F9C(const char* dict, const char* key);
void* fn_1_1A2B38(const char* name);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
s32 fn_1_FB48(void* obj);
s32 fn_1_439F0(void* id);

s32 fn_1_4354C(void* obj, void* data, s32 mode);

s32 fn_1_434D4(void) {
    fn_1_4BA9C(lbl_1_data_5A00, fn_1_E414(lbl_1_bss_34B8[0]) == 0);
    return 0;
}

s32 fn_1_4351C(void) {
    fn_1_4354C(0, 0, 1);
    return 0;
}

s32 fn_1_4354C(void* obj, void* data, s32 mode) {
    char* base = lbl_1_data_5830;
    s32 index;
    if (obj != 0) {
        s32 id = fn_1_439F0((void*)fn_1_FB48(obj));
        switch (mode) {
        case 0:
            lbl_1_bss_E448[id].isNew = 0;
            lbl_1_bss_E448[id].who = *(s32*)((char*)obj + 0x24);
            lbl_1_bss_E448[id].time = *(s32*)((char*)obj + 0x20);
            break;
        case 4:
            lbl_1_bss_E448[id].isNew = 0;
            lbl_1_bss_E448[id].who = 0;
            break;
        default:
            for (s32 i = 0; i < 13; i++) {
                lbl_1_bss_E448[i].isNew = 0;
                lbl_1_bss_E448[i].who = 0;
            }
            fn_1_4B730(base + 0x1D0, fn_1_1A2B38(base + 0x1D8));
            return 1;
        }
        index = id + 1;
        if ((u32)index >= 13) {
            fn_1_4B730(base + 0x1D0, fn_1_1A2B38(base + 0x1E0));
            return 1;
        }
    } else {
        index = 0;
    }
    void* msg = fn_1_4C084(base + 0x1BC);
    s32 flag = fn_8003D81C(fn_1_4B4AC(base + 0x1B0, 0), msg) == 0;
    Screen* screen = fn_1_144BDC(fn_1_136A10(*(void**)((char*)lbl_1_bss_730[0] + 0x54), 0), base + 0x1C4);
    screen->v20(0);
    screen->v28(0);
    void* item = fn_1_F710(fn_1_136A10(*(void**)((char*)lbl_1_bss_730[0] + 0x54), 0), flag);
    fn_1_FB0C(item, ((void**)(base + 0xBC))[index]);
    *((u8*)item + 0x14) = 1;
    screen->v80(item);
    fn_1_46078(screen, 8, (void*)fn_1_4354C, 0);
    return 0;
}

static inline void FormatTime(char* buf, const char* fmt, u32 ms) {
    fn_1_13A2DC(buf, 0x10, fmt, ms / 60000, ms / 1000 % 60, ms / 10 % 100);
}

s32 fn_1_4375C(void* message) {
    char* bss = lbl_1_bss_DE98;
    char* base = lbl_1_data_5830;
    fn_1_E528(0, 0);
    s32 id = fn_1_439F0(fn_1_4B37C(base + 0x1C8, 0));
    if (id == -1) {
        fn_1_4BA9C(base + 0x2F0, 0);
        fn_1_4B730(base + 0x300, fn_1_9F9C(base + 0x180, base + 0x30C));
    } else {
        Record* record = &((Record*)(bss + 0x5B0))[id];
        s32 who = record->who;
        if (record->isNew) {
            fn_1_4BC60(base + 0x2F0, 1);
            fn_1_4B730(base + 0x300, fn_1_4C084(base + 0x320));
        } else if (who != 0) {
            FormatTime(bss + 0x580, base + 0x340, record->time);
            fn_1_4BC60(base + 0x2F0, 1);
            fn_1_4B730(base + 0x300, fn_1_1A2B38(bss + 0x580));
            const char** names = (const char**)(base + 0x2B0);
            fn_1_4B730(base + 0x350, fn_1_1A2B38(who < 1 || who > 16 ? names[0] : names[who - 1]));
        } else {
            fn_1_4BC60(base + 0x2F0, 0);
            fn_1_4B730(base + 0x300, fn_1_9F9C(base + 0x180, base + 0x30C));
        }
        FormatTime(bss + 0x590, base + 0x340, ((u32*)(bss + 0x518))[id]);
        fn_1_4B730(base + 0x35C, fn_1_1A2B38(bss + 0x590));
        FormatTime(bss + 0x5A0, base + 0x340, ((u32*)(bss + 0x54C))[id]);
        fn_1_4B730(base + 0x368, fn_1_1A2B38(bss + 0x5A0));
    }
    fn_1_4C128(message);
    return 1;
}

s32 fn_1_439F0(void* id) {
    for (s32 i = 0; i < 13; i++) {
        if ((s32)id == lbl_1_data_58EC[i]) {
            return i;
        }
    }
    return -1;
}

s32 fn_1_43A30(void) {
    char* base = lbl_1_data_5830;
    void* msg = fn_1_4C084(base + 0x1BC);
    s32 flag = fn_8003D81C(fn_1_4B4AC(base + 0x1B0, 0), msg) == 0;
    Screen* screen = fn_1_144BDC(fn_1_136A10(*(void**)((char*)lbl_1_bss_730[0] + 0x54), 0), base + 0x1C4);
    screen->v20(0);
    screen->v28(1);
    void* item = fn_1_F710(fn_1_136A10(*(void**)((char*)lbl_1_bss_730[0] + 0x54), 0), flag);
    fn_1_FB0C(item, fn_1_4B37C(base + 0x1C8, 0));
    screen->v80(item);
    fn_1_46078(screen, 13, 0, 0);
    return 1;
}
}
