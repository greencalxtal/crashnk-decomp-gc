// main_rel unit .text 0x45790-0x45CA4
#include "global.h"

// Object allocated through the menu heap; vtable pointer at +4.
struct Object {
    void* heap;
    virtual void v08();
};
struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(s32 size);
};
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
    virtual s32 v38(s32 a);
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual u8 v50();
};
struct Heap {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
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
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void* allocAligned(s32 size, s32 align);
};

extern "C" {
struct Slot {
    void* obj;
    u8 f4, f5, f6;
    s32 f8;
    u8 fC, fD;
};

extern void* lbl_1_bss_730[];
extern Slot lbl_1_bss_F0B8[];
extern Screen* lbl_1_bss_F08C[];
extern char lbl_1_bss_EA10[];
extern char lbl_1_data_55C0[];
extern char lbl_1_data_577C[];
extern char lbl_1_data_6138[];
extern char lbl_1_data_8F4C[];
extern char lbl_1_data_8F50[];
extern char lbl_1_data_8F60[];
extern char lbl_1_data_9170[];
void* fn_1_136A10(void* a, s32 b);
Screen* fn_1_144BDC(void* a, const char* name);
void fn_1_46078(Screen* screen, s32 id, void* callback, void* data);
void* fn_1_F710(void* a, s32 b);
void fn_1_4B730(const char* msg, void* str);
void* fn_1_1A2B38(const char* name);
u8 fn_1_1A2EDC(u8 a, u8 b, u8 c);
void fn_1_1677E0(void* a, void* buf, s32 size);
void fn_1_45CA4(void* a);
s32 fn_1_45A74(Object* self);

static inline void* MenuHeap() {
    return fn_1_136A10(*(void**)((char*)lbl_1_bss_730[0] + 0x54), 0);
}

static inline void InitObject(void* p, void* heap, void* vtable, s32 type) {
    char* obj = (char*)p;
    *(void**)obj = heap;
    *(void**)(obj + 4) = vtable;
    *(u8*)(obj + 8) = 0;
    *(s32*)(obj + 0xC) = type;
    *(s32*)(obj + 0x10) = 0;
}

static inline void InitSlot(Slot* slot, void* obj, u8 active) {
    slot->obj = obj;
    slot->f4 = 0;
    slot->f5 = active;
    slot->f6 = active;
    slot->f8 = 0;
    slot->fC = 0;
    slot->fD = 0;
}

s32 fn_1_45790(void) {
    Allocator* heap = (Allocator*)MenuHeap();
    void* obj = heap->alloc(0x20);
    if (obj != 0) {
        InitObject(obj, heap, lbl_1_data_9170, 1);
    }
    InitSlot(&lbl_1_bss_F0B8[0], obj, 1);

    heap = (Allocator*)MenuHeap();
    obj = heap->alloc(0x20);
    if (obj != 0) {
        InitObject(obj, heap, lbl_1_data_55C0, 4);
        *((u8*)obj + 0x1C) = 0;
        *(s32*)((char*)obj + 0x10) = 0;
        *(s32*)((char*)obj + 0x14) = 0;
    }
    InitSlot(&lbl_1_bss_F0B8[1], obj, 0);

    heap = (Allocator*)MenuHeap();
    obj = heap->alloc(0x14);
    if (obj != 0) {
        InitObject(obj, heap, lbl_1_data_577C, 5);
    }
    InitSlot(&lbl_1_bss_F0B8[2], obj, 0);

    InitSlot(&lbl_1_bss_F0B8[3], fn_1_F710(MenuHeap(), 1), 0);
    lbl_1_bss_F0B8[4].obj = 0;

    Screen* screen = fn_1_144BDC(MenuHeap(), lbl_1_data_8F4C);
    screen->v20(0);
    screen->v28(1);
    fn_1_46078(screen, 1, (void*)fn_1_45A74, 0);
    return 0;
}

s32 fn_1_45A74(Object* self) {
    for (u32 i = 0; i < 7; i++) {
        Object* obj = (Object*)lbl_1_bss_F0B8[i].obj;
        if (obj != 0 && obj != self) {
            obj->v08();
        }
        lbl_1_bss_F0B8[i].obj = 0;
    }
    return 1;
}

s32 fn_1_45AF4(void) {
    char* base = lbl_1_data_6138;
    char* bss = lbl_1_bss_EA10;
    Screen*& screen = *(Screen**)(bss + 0x67C);
    if (screen != 0) {
        return 0;
    }
    fn_1_4B730(base + 0x2E18, fn_1_1A2B38(base + 0x2E20));
    screen = fn_1_144BDC(MenuHeap(), base + 0x2E14);
    Heap* heap = *(Heap**)((char*)lbl_1_bss_730[0] + 0x58);
    void* buffer = heap->allocAligned(0xC000, 0x20);
    *(void**)(bss + 0x6A4) = buffer;
    fn_1_1677E0(*(void**)((char*)screen + 0x1C), buffer, 0xC000);
    if (!screen->v50()) {
        fn_1_4B730(base + 0x2E18, fn_1_1A2B38(base + 0x2E28));
        fn_1_1A2EDC(0, 0, 0);
    }
    *(u8*)(bss + 0x6A0) = 1;
    return 0;
}

s32 fn_1_45C0C(void* a) {
    Screen* screen = lbl_1_bss_F08C[0];
    if (screen == 0) {
        return 0;
    }
    if (screen->v38(0) == 0) {
        fn_1_45CA4(a);
        fn_1_4B730(lbl_1_data_8F50, fn_1_1A2B38(lbl_1_data_8F60));
        fn_1_1A2EDC(0, 0, 0);
    }
    return 0;
}
}
