// main_rel unit .text 0x7D0D4-0x7D218
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Ctrl {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14(s32 a, s32 b, u32* color);
    u8 on; // 0x04
};

struct Value {
    u8 pad0[0x1C];
    f32 value; // 0x1C
};

struct Values {
    u8 pad0[0x2E0];
    Value* v[3]; // 0x2E0
};

struct Slot {
    u8 on;     // 0x00
    u32 color; // 0x04
};

struct Settings {
    s32 unk0;
    f32 v[3];     // 0x04
    Slot slot[4]; // 0x10
};

struct Out {
    u8 pad0[0x6C];
    f32 v[3]; // 0x6C
};

extern "C" Values* lbl_1_bss_43CDC;
extern "C" void* lbl_1_bss_7178;
extern "C" f32 lbl_1_rodata_149FC;
extern "C" Ctrl* fn_1_208DC(void* list, s32 index);

extern "C" void fn_1_7D0D4(Settings* s) {
    Values* g = lbl_1_bss_43CDC;
    if (g->v[0]) {
        g->v[0]->value = s->v[0];
    }
    if (g->v[1]) {
        g->v[1]->value = s->v[1];
    }
    if (g->v[2]) {
        g->v[2]->value = s->v[2];
    }
    void* list = lbl_1_bss_7178;
    for (s32 i = 0; i < 4; i++) {
        Ctrl* c = fn_1_208DC(list, i);
        if (c) {
            u32 color = s->slot[i].color;
            c->v14(0, 0, &color);
            c->on = s->slot[i].on;
        }
    }
}

extern "C" void fn_1_7D1AC(Out* out) {
    Values* g = lbl_1_bss_43CDC;
    out->v[0] = g->v[0] ? g->v[0]->value : lbl_1_rodata_149FC;
    out->v[1] = g->v[1] ? g->v[1]->value : lbl_1_rodata_149FC;
    out->v[2] = g->v[2] ? g->v[2]->value : lbl_1_rodata_149FC;
}
