// REL unit .text 0x22E904..0x22EAC0 (2 functions, retail fn_1_22E904 and fn_1_22E964).
//
//   fn_1_22E904 (96 B): calls the virtual at vtbl +0x2AC of arg, reads the pixel
//     metrics with GXReadPixMetric and stores the second value at self +0xC.
//   fn_1_22E964 (348 B): takes the object at Q->items[Q->n - 5] (Q = self +0xC),
//     holds a reference to it, keeps it only when fn_8005A5AC accepts it, calls
//     fn_1_22F150 for it, runs the virtual at vtbl +0x54 of every item of Q with
//     arg, sets self +0x11 and releases the two references.
// Flags: cflags_rel (GC/2.7), see configure.py.

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct Ref {
    u8 _00[4];
    s32 rc;
};

extern "C" {
void GXReadPixMetric(u32* top_pixels_in, u32* top_pixels_out, u32* bot_pixels_in, u32* bot_pixels_out,
                     u32* clr_pixels_in, u32* copy_clks);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_1_22F150(void* self, void* arg);
void fn_800590E4(void* obj);
extern void* lbl_80239490;         // class meta (pointer)
}

static void addref(void* p) {
    ((Ref*)p)->rc += 1;
}

static void release(void* p) {
    Ref* r = (Ref*)p;
    r->rc -= 1;
    if (((u32)r->rc & 0x007FFFFFu) == 0) {
        fn_800590E4(p);
    }
}

extern "C" void fn_1_22E904(void* self, void* arg) {
    void** vt = *(void***)arg;
    ((void (*)(void*))vt[0x2AC / 4])(arg);

    u32 a, b, c, d, e, f;
    GXReadPixMetric(&a, &b, &c, &d, &e, &f);
    *(u32*)((u8*)self + 0xC) = b;
}

extern "C" void fn_1_22E964(void* self, void* arg) {
    u8* s = (u8*)self;
    u8* q = (u8*)*(void**)(s + 0xC);
    s32 n = *(s32*)(q + 0x8);
    void** items = *(void***)(q + 0x10);
    void* p1 = items[n - 5];
    if (p1) {
        addref(p1);
    }

    void* held = p1;
    if (held && fn_8005A5AC(held, lbl_80239490) == 0) {
        held = 0;
    }
    if (held) {
        addref(held);
        fn_1_22F150(self, arg);
    }

    for (s32 i = 0; i < *(s32*)(*(u8**)(s + 0xC) + 0x8); i++) {
        u8* cur = *(u8**)(s + 0xC);
        void* o = ((void**)*(void**)(cur + 0x10))[i];
        void** vt = *(void***)o;
        ((void (*)(void*, void*))vt[0x54 / 4])(o, arg);
    }
    s[0x11] = 1;

    if (held) {
        release(held);
    }
    if (p1) {
        release(p1);
    }
}
