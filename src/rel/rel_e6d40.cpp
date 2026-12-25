// REL unit .text 0xE6D40..0xE7394 (HUD: widget constructors with chained children).
//
// fn_1_E6D40 allocates a 0xCC widget from a manager (vtable slot 0x1C) and
// builds it; fn_1_E6FD0 builds an existing widget. Both set up up to three
// levels of child widgets. Every level calls the vtable slot 0x2C with 0.
// Equivalent: the child chain is written out level by level as in retail; a
// NULL child skips its vtable call (retail calls through NULL there).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Widget;

struct VT {
    u8 pad00[0x1C];
    void* (*alloc)(void* mgr, u32 size);     // 0x1C
    u8 pad20[0xC];
    void (*fn2c)(Widget* self, s32 arg);     // 0x2C
};

struct Mgr {
    const VT* vt;                            // 0x00
};

struct Widget {
    Mgr* mgr;                                // 0x00
    const VT* vt;                            // 0x04
    u8 pad08[0x70];
    s32 f78;                                 // 0x78
    s32 f7c;                                 // 0x7C
    f32 f80;                                 // 0x80
    s32 f84;                                 // 0x84
    s32 f88;                                 // 0x88
    u8 flag8c;                               // 0x8C
    u8 pad8d[3];
    Widget* child;                           // 0x90
    f32 f94;                                 // 0x94
    f32 f98;                                 // 0x98
    f32 f9c;                                 // 0x9C
    f32 fa0;                                 // 0xA0
    f32 fa4;                                 // 0xA4
    s32 fa8;                                 // 0xA8
    s32 fac;                                 // 0xAC
    s32 fb0;                                 // 0xB0
    u8 padb4[4];
    u8 fb8;                                  // 0xB8
    u8 fb9;                                  // 0xB9
    u8 fba;                                  // 0xBA
};

extern "C" {
void* fn_1_EE418(void* self, void* mgr);
void* fn_1_E7350(s32 size, void* mgr);
void fn_1_E7388(f32* dst, f32 a, f32 b);
Widget* fn_1_E6FD0(Widget* o, Mgr* mgr, u8 flag);
extern u8 lbl_1_data_14960[];
}

static void callFn2c(Widget* w) {
    w->vt->fn2c(w, 0);  // retail: no null check on a failed alloc
}

// Shared widget setup: base constructor, field defaults, then vtable slot 0x2C.
// viaCall: child widgets set their float pairs through fn_1_E7388, the top widget stores them inline.
static void initWidget(Widget* w, Mgr* mgr, u8 flag, bool viaCall) {
    fn_1_EE418(w, mgr);
    w->vt = (const VT*)lbl_1_data_14960;
    w->f78 = 0;
    w->f7c = 0;
    w->f80 = 0.0f;
    w->f84 = -1;
    w->f88 = 0;
    w->flag8c = flag;
    w->child = 0;
    if (viaCall) {
        fn_1_E7388(&w->f94, 575.0f, 132.0f);
        fn_1_E7388(&w->f9c, 10.0f, 10.0f);
    } else {
        w->f94 = 575.0f;
        w->f98 = 132.0f;
        w->f9c = 10.0f;
        w->fa0 = 10.0f;
    }
    w->fa4 = 200.0f;
    w->fa8 = 5;
    w->fac = 100;
    w->fb0 = -1;
    w->fb8 = 1;
    w->fb9 = 0;
    w->fba = 0;
    callFn2c(w);
}

extern "C" Widget* fn_1_E6D40(Mgr* mgr, u8 flag) {
    Widget* o = (Widget*)fn_1_E7350(0xCC, mgr);
    if (o == 0) {
        return 0;
    }
    initWidget(o, mgr, flag, false);
    if (o->flag8c == 0) {
        Mgr* m1 = o->mgr;
        Widget* in = (Widget*)fn_1_E7350(0xCC, m1);
        if (in != 0) {
            initWidget(in, m1, 1, true);
            if (in->flag8c == 0) {
                Mgr* m2 = in->mgr;
                Widget* r = (Widget*)fn_1_E7350(0xCC, m2);
                if (r != 0) {
                    r = fn_1_E6FD0(r, m2, 1);
                }
                in->child = r;
                callFn2c(in->child);
            }
        }
        o->child = in;
        callFn2c(o->child);
    }
    return o;
}

extern "C" Widget* fn_1_E6FD0(Widget* o, Mgr* mgr, u8 flag) {
    initWidget(o, mgr, flag, false);
    if (o->flag8c == 0) {
        Mgr* m1 = o->mgr;
        Widget* in = (Widget*)fn_1_E7350(0xCC, m1);
        if (in != 0) {
            initWidget(in, m1, 1, true);
            if (in->flag8c == 0) {
                Mgr* m2 = in->mgr;
                Widget* in2 = (Widget*)fn_1_E7350(0xCC, m2);
                if (in2 != 0) {
                    initWidget(in2, m2, 1, true);
                    if (in2->flag8c == 0) {
                        Mgr* m3 = in2->mgr;
                        Widget* r = (Widget*)fn_1_E7350(0xCC, m3);
                        if (r != 0) {
                            r = fn_1_E6FD0(r, m3, 1);
                        }
                        in2->child = r;
                        callFn2c(in2->child);
                    }
                }
                in->child = in2;
                callFn2c(in->child);
            }
        }
        o->child = in;
        callFn2c(o->child);
    }
    return o;
}

extern "C" void* fn_1_E7350(s32 size, void* mgr) {
    Mgr* m = (Mgr*)mgr;
    return m->vt->alloc(mgr, (u32)size);
}

extern "C" void fn_1_E7388(f32* dst, f32 a, f32 b) {
    dst[0] = a;
    dst[1] = b;
}
