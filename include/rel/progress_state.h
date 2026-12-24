// Progression state object shared by the 0x7F298..0x811B8 units. Names are local
// placeholders: only offsets, globals and call targets are verified from retail.
#ifndef PROGRESS_STATE_H
#define PROGRESS_STATE_H

#include "dolphin/types.h"

struct Heap {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void free(void* p); // 0x2c
};

struct Sub {
    void* x0;
    virtual void release(); // vptr at 0x4, slot 0x8
};

struct Entry {
    u8 pad0[0x20];
    char* x20;
    char* x24;
    char* x28;
};

struct Sub34 : Sub {
    Entry* table; // 0x8
    void* xC;
};

struct Sub30 : Sub {
    u8 pad8[0xC4 - 0x8];
    s32 xC4;
    s32 xC8;
};

struct Self {
    Heap* heap;   // 0x00
    void* x4;
    void* x8;
    void* xC;
    void* x10;
    void* x14;
    void* x18;
    void* x1C;
    void* x20;
    void* x24;
    void* x28;
    void* x2C;
    Sub30* x30;
    Sub34* x34;
    void* x38;
    void* x3C;
    u8 pad40[0xB0 - 0x40];
    u8 xB0;
    s8 xB1;
    u8 xB2;
    u8 padB3;
    u8 xB4;
    u8 xB5;
    u8 padB6[0x182 - 0xB6];
    u8 x182;
    u8 x183;
    u8 x184;
    u8 pad185[3];
    s32 x188;
    u8 pad18C[0x1A0 - 0x18C];
    s32 x1A0;
    s32 x1A4;
    u8 pad1A8[8];
    s32 x1B0;
    char x1B4[0x28];
    f32 x1DC;
    f32 x1E0;
    f32 x1E4;
    f32 x1E8;
    f32 x1EC;
    f32 x1F0;
    s32 x1F4;
    u8 x1F8;
    u8 x1F9;
};

struct Settings {
    u8 pad0[0x17C];
    s32 x17C;
    s32 x180;
    s32 x184;
};

extern "C" {
extern Settings* lbl_1_bss_28B0;
extern char lbl_1_data_EA78[]; // string pool
}

#endif
