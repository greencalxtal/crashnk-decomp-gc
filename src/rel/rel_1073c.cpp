// REL unit .text 0x1073C..0x11140: viewport split setup, track igb loader and
// scene render-state init (boot / track loading).
// EQUIVALENT, not matching (see the rows in docs/EQUIVALENT.md): refcount
// releases and vtable calls are written with local helpers; the 1.0f constants
// are literals (lbl_1_rodata_18C = 1.0f). Calls to fn_1_ADDB8 pass 0 as third
// argument: retail leaves r5 as whatever the previous call left in several arms.

extern "C" {

struct EqObj {
    void** vt;      // 0x00
    unsigned rc;    // 0x04 (low 23 bits: reference count)
};

struct EqVp {       // viewport owner
    int f0, f4;
    int f8;         // owner id
    int fC, f10;
    int f14;        // 0x14 -> 0x34 in retail layout is not used here
};

struct EqCam {
    void** vt;      // 0x00
    unsigned rc;    // 0x04
    int f8, fC, f10;
    int f14;        // width
    int f18;        // height
    int f1C;        // x
    int f20;        // y
};

struct EqList {     // refcounted array
    int f0;
    unsigned rc;
    int count;
    int fC;
    EqObj** items;  // 0x10
};

struct EqSub { int f0; unsigned rc; };

struct EqNode {
    int f0;
    unsigned rc;
    int f8, fC, f10;
    EqSub* f14;         // 0x14
    char f18;           // 0x18
    EqSub* f1C;         // 0x1C
};

struct EqCtx { char pad[0x60]; int f60; };
struct EqGlob { char pad[0x18]; void* f18; };
struct EqPanel {
    void** f0;      // 0x00 allocator object
    int f4;
    int f8;         // owner id
    int fC;
    EqSub* f10;     // 0x10
    int f14, f18, f1C;
    int f20;        // 0x20
    EqObj* f24;     // 0x24
    int f28;
    char f2C, f2D;
};

extern int fn_1_ACFCC(int);
extern EqCam* fn_1_1EA6D4(int);
extern EqNode* fn_1_1EB848(int);
extern void fn_1_ADDB8(int, void*, int);
extern void fn_1_ADDDC(int, void*);
extern void fn_800590E4(void*);
extern void fn_1_13A2DC(char*, int, const char*, ...);
extern EqList* fn_1_6EE4(void*, char*);
extern unsigned char fn_8005A5AC(void*, int);
extern void fn_1_36E20(void*, void*, void*, void*, void*);
extern void fn_80112E94(void*, int);
extern int fn_1_17ECE4(int);
extern EqObj* fn_800F5AD0(int);
extern EqObj* fn_8009ACD8(int);
extern EqObj* fn_8008ABC0(int);
extern EqObj* fn_80092D18(int);
extern EqObj* fn_800924F0(int);
extern EqObj* fn_80089F80(int);
extern EqObj* fn_80089144(int);
extern void fn_8005B9F8(int, void*);

extern EqCtx* lbl_1_bss_730;
extern char lbl_1_bss_49D68;
extern char* lbl_1_bss_58FB8;
extern void* lbl_1_bss_E78;
extern void* lbl_1_bss_B130;
extern EqGlob* lbl_1_bss_60990;
extern int lbl_802413B0;
extern char lbl_1_data_2180[];
extern char lbl_1_data_2194[];
extern char fn_1_FBA4[];

}

static inline void eq_release(void* o) {
    EqObj* p = (EqObj*)o;
    if (p != 0) {
        p->rc = p->rc - 1;
        if (!(p->rc & 0x7FFFFF))
            fn_800590E4(p);
    }
}

typedef void (*EqFn1)(EqObj*, int);
typedef void (*EqFn2)(EqObj*, void*, void*);

static void eq_view(int owner, int pc, int x, int y, int w, int h) {
    EqCam* c = fn_1_1EA6D4(pc);
    c->f1C = x;
    c->f20 = y;
    c->f14 = w;
    c->f18 = h;
    fn_1_ADDB8(owner, c, 0);
    eq_release(c);
}

// self+0x8 owner id, self+0x34 / +0x38 base width / height.
extern "C" void fn_1_1073C(char* self, int mode) {
    int owner = *(int*)(self + 0x8);
    int pc = lbl_1_bss_730->f60;
    int w = *(int*)(self + 0x34) * fn_1_ACFCC(owner);
    int h = *(int*)(self + 0x38) * fn_1_ACFCC(owner);
    lbl_1_bss_49D68 = mode > 2;
    switch (mode) {
    case 1:
        eq_view(owner, pc, 0, 0, w, h);
        break;
    case 2: {
        int h2 = h / 2;
        eq_view(owner, pc, 0, 0, w, h2);
        eq_view(owner, pc, 0, h2, w, h2);
        break;
    }
    case 3: {
        int w2 = w / 2;
        int h2 = h / 2;
        eq_view(owner, pc, 0, 0, w2, h2);
        eq_view(owner, pc, w2, 0, w2, h2);
        eq_view(owner, pc, 0, h2, w2, h2);
        break;
    }
    case 4: {
        int w2 = w / 2;
        int h2 = h / 2;
        eq_view(owner, pc, 0, 0, w2, h2);
        eq_view(owner, pc, w2, 0, w2, h2);
        eq_view(owner, pc, 0, h2, w2, h2);
        eq_view(owner, pc, w2, h2, w2, h2);
        break;
    }
    }
}

extern "C" void fn_1_10B60(void) {
    void** o = (void**)lbl_1_bss_58FB8;
    ((void (*)(void*))((void**)*o)[0x6C / 4])(o);
}

extern "C" void* fn_1_10B98(void* self, int i) {
    return lbl_1_bss_58FB8 + (i << 6) + 0x24;
}

extern "C" void* fn_1_10BB0(void* self, int i) {
    return lbl_1_bss_58FB8 + (i << 6) + 0x124;
}

extern "C" void fn_1_10BC8(EqPanel* self, int name) {
    char path[0x100];
    fn_1_13A2DC(path, 0x100, lbl_1_data_2180, name);
    EqList* list = fn_1_6EE4(lbl_1_bss_E78, path);
    if (list != 0) {
        int idx = 0;
        while (idx < list->count) {
            EqObj* it = list->items[idx];
            if (it == 0 || fn_8005A5AC(it, lbl_802413B0) == 0)
                it = 0;
            if (it != 0) {
                EqNode* node = fn_1_1EB848(lbl_1_bss_730->f60);
                node->f18 = 1;
                EqSub* sub = ((EqNode*)it)->f14;
                if (sub != 0)
                    sub->rc = sub->rc + 1;
                eq_release(node->f1C);
                node->f1C = sub;
                node->rc = node->rc + 1;
                eq_release(list->items[idx]);
                if (list->count != 0 && idx >= 0 && idx < list->count)
                    list->items[idx] = (EqObj*)node;
                self->f10 = node->f1C;
                eq_release(node);
                break;
            }
            idx++;
        }
        fn_1_ADDDC(self->f8, list);
        eq_release(list);
    }
    void** alloc = self->f0;
    EqObj* box = ((EqObj* (*)(void**, int))((void**)*alloc)[0x1C / 4])(alloc, 8);
    if (box != 0) {
        box->vt = alloc;
        box->rc = 0;
    }
    fn_1_36E20(lbl_1_bss_B130, box, lbl_1_data_2194, self->f0, fn_1_FBA4);
    lbl_1_bss_60990->f18 = box;
    if (self->f10 != 0) {
        fn_80112E94(self->f10, (int)self->f24);
        self->f28 = 1;
        self->f2D = 0;
    }
}

extern "C" void fn_1_10E4C(EqPanel* self) {
    if (self->f24 != 0)
        return;
    int pc = lbl_1_bss_730->f60;
    self->f20 = fn_1_17ECE4(pc);
    EqObj* scene = fn_800F5AD0(pc);
    int target = ((int*)scene)[0x20 / 4];
    float v[4];

    EqObj* a = fn_8009ACD8(pc);
    ((EqFn1)a->vt[0x74 / 4])(a, 1);
    fn_8005B9F8(target, a);

    EqObj* b = fn_8008ABC0(pc);
    v[0] = v[1] = v[2] = v[3] = 1.0f;
    ((EqFn2)b->vt[0x74 / 4])(b, v, 0);
    fn_8005B9F8(target, b);

    EqObj* c = fn_80092D18(pc);
    float v2[4];
    v2[0] = v2[1] = v2[2] = v2[3] = 1.0f;
    ((EqFn2)c->vt[0x80 / 4])(c, v2, 0);
    float v3[4];
    v3[0] = v3[1] = v3[2] = v3[3] = 1.0f;
    ((EqFn2)c->vt[0x78 / 4])(c, v3, 0);
    fn_8005B9F8(target, c);

    EqObj* d = fn_800924F0(pc);
    ((EqFn1)d->vt[0x74 / 4])(d, 0);
    fn_8005B9F8(target, d);

    EqObj* e = fn_80089F80(pc);
    ((EqFn1)e->vt[0x74 / 4])(e, 1);
    fn_8005B9F8(target, e);

    EqObj* f = fn_80089144(pc);
    ((EqFn1)f->vt[0x74 / 4])(f, 4);
    ((EqFn1)f->vt[0x78 / 4])(f, 5);
    fn_8005B9F8(target, f);

    fn_80112E94(scene, self->f20);
    self->f24 = scene;
    eq_release(f);
    eq_release(e);
    eq_release(d);
    eq_release(c);
    eq_release(b);
    eq_release(a);
}
