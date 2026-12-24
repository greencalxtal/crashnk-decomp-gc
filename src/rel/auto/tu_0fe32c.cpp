// main_rel unit .text 0xFE32C-0xFE764: HUD target label (FE32C).
// Shows the widget, then looks through the kart's list (fn_1_4E498 iterator,
// fn_1_1B804 begin) for the nearest candidate (type 0x31 always, type 0x32 when
// the race flag is set), keeps the best one, and when it lies within the
// camera's forward cone picks a label string (table at 15D10 by the candidate's
// index, or a formatted number) and sets it on the widget.
// The control flow is the retail list walk, kept as labelled blocks: each label
// is one block of the original, so the loop shape is not reflowed.
#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern "C" void* lbl_1_bss_12C5C; // race record / kart list
extern "C" void* lbl_1_bss_28B0;  // race state
extern "C" char lbl_1_data_15170[];
extern "C" s32 lbl_1_rodata_15D10[6];
extern "C" f32 lbl_1_rodata_15D28;
extern "C" f32 lbl_1_rodata_15D2C;
extern "C" f32 lbl_1_rodata_15D40;

extern "C" void* fn_1_4EDC8(void* list, s32 idx);
extern "C" void fn_1_4E498(void* out, void* pool, s32 mask, s32 type);
extern "C" void fn_1_1B804(void* out, void* list);
extern "C" void* fn_1_59F14(void* kart);
extern "C" s32 fn_1_9F9C(void* a, void* b);
extern "C" s32 fn_1_AE5EC(s32 a);
extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_EDD8C(void* text, void* str);

static void setVisible(void* self, s32 visible) {
    void** vt = *(void***)((char*)self + 4);
    ((void (*)(void*, s32))vt[0x2C / 4])(self, visible);
}

extern "C" void fn_1_FE32C(void* self) {
    char* s = (char*)self;
    char* base = lbl_1_data_15170;
    char* name = base + 0x110;
    void* kart;
    char* p28;
    char itb[16];
    char nr[16];
    void* lst;
    void* cur;
    void* beg;
    char* item;
    char* d;
    char* cam;
    char buf[0x20];
    s32 key;
    s32 keyHi;
    s32 r24 = 0;
    s32 r23 = 0;
    s32 type;
    u8 flag;
    u8 r28;
    f32 best = lbl_1_rodata_15D28;
    f32 bx = 0.0f;
    f32 by = 0.0f;
    f32 bz = 0.0f;
    f32 px;
    f32 py;
    f32 pz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d2;
    f32 len;
    f32 inv;
    f32 dot;

    setVisible(self, 1);
    kart = fn_1_4EDC8(lbl_1_bss_12C5C, *(s32*)(s + 0x1C));
    if (kart == 0) {
        goto end;
    }
    p28 = (char*)lbl_1_bss_28B0;
    r28 = *(u8*)(p28 + 0x80);
    fn_1_4E498(itb, lbl_1_bss_12C5C, -1, 0xFF);
    lst = *(void**)(itb + 0);
    cur = *(void**)(itb + 4);
    key = *(s32*)(itb + 8);
    keyHi = key + 0x10000;
    flag = *(u8*)(itb + 0xC);

top:
    fn_1_1B804(nr, lst);
    beg = *(void**)nr;
    if (beg == cur) {
        goto proc;
    }
    if (r24 == 0) {
        goto end;
    }
    goto post;

proc:
    item = *(char**)((char*)cur + 8);
    type = *(u8*)(item + 0xC);
    if (type == 0x31) {
        d = *(char**)(item + 8);
    } else {
        if (r28 == 0 || type != 0x32) {
            goto next;
        }
        d = *(char**)(item + 8);
        if (*(u8*)(d + 0x40) == 0) {
            goto next;
        }
    }
    px = *(f32*)(d + 0xC);
    py = *(f32*)(d + 0x10);
    pz = *(f32*)(d + 0x14);
    dx = px - *(f32*)((char*)kart + 0x58);
    dy = py - *(f32*)((char*)kart + 0x5C);
    dz = pz - *(f32*)((char*)kart + 0x60);
    d2 = dz * dz + (dx * dx + dy * dy);
    if (d2 >= best) {
        goto next;
    }
    best = d2;
    bx = px;
    by = py;
    bz = pz;
    r24 = type;
    if (type != 0x31) {
        goto next;
    }
    r23 = *(s32*)(item + 0x50);

next:
    cur = *(void**)cur;

e4f0:
    fn_1_1B804(nr, lst);
    if (*(void**)nr != cur) {
        goto e4c4;
    }
    goto top;

e4c4:
    item = *(char**)((char*)cur + 8);
    if (keyHi == 0xFFFF) {
        goto top;
    }
    if ((*(u32*)(item + 0x10) & (u32)key) != 0) {
        goto top;
    }
    if (*(u8*)(item + 0xC) == flag) {
        goto top;
    }
    cur = *(void**)cur;
    goto e4f0;

post:
    cam = (char*)fn_1_59F14(kart);
    dx = bx - *(f32*)((char*)kart + 0x58);
    dy = by - *(f32*)((char*)kart + 0x5C);
    dz = bz - *(f32*)((char*)kart + 0x60);
    d2 = dz * dz + (dx * dx + dy * dy);
    len = d2;
    if (d2 > lbl_1_rodata_15D2C) {
        len = sqrtf(d2);
    }
    inv = lbl_1_rodata_15D40 / len;
    dx = dx * inv;
    dy = dy * inv;
    dz = dz * inv;
    // Dot of the unit direction with the camera's forward axis (+0x10..+0x18).
    dot = dy * *(f32*)(cam + 0x14);
    dot = dx * *(f32*)(cam + 0x10) + dot;
    dot = dz * *(f32*)(cam + 0x18) + dot;
    if (dot <= lbl_1_rodata_15D2C) {
        goto end;
    }
    if (r24 == 0x31) {
        s32 idx = r23;
        s32 v;
        if (idx < 0 || idx >= 6) {
            idx = 0;
        }
        v = lbl_1_rodata_15D10[idx];
        name = (char*)(s32)fn_1_9F9C(base + 0x114, (void*)v);
    } else {
        s32 n = fn_1_AE5EC(*(s32*)(p28 + 0x9C));
        fn_1_13A2DC((u8*)buf, 0x20, base + 0x120, n);
        name = (char*)(s32)fn_1_9F9C(base + 0x114, buf);
    }

end:
    fn_1_EDD8C(self, name);
}
