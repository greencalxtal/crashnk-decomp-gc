// REL unit .text 0x201218..0x2017F4: removal/registration/update
// family over the lbl_1_bss_5B608 list and the f1C/f20/f38 slots.
// Verified against the retail disassembly (fn_8011318C takes the
// f38 object in r3; fn_1_1FD7F8 takes (f38, arg1+4); fn_800288A4
// takes (list, index)).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt { void** vt; u32 rc; };

struct List608 {
    void** vt;           // +0x00
    u32 rc;              // +0x04
    s32 count8;          // +0x08
    s32 capC;            // +0x0C
    void** items10;      // +0x10
};

struct Vt50 {
    u8 pad000[0x50];
    s32 (*slot50)(void* self);                  // +0x50
    void (*slot54)(void* self, s32 a);          // +0x54
};

struct Vt80 {
    u8 pad000[0x80];
    void (*slot80)(void* self, void* a);        // +0x80
    u8 pad84[0x8C - 0x84];
    void (*slot8C)(void* self, void* a);        // +0x8C
    u8 pad90[0x94 - 0x90];
    s32 (*slot94)(void* self, s32 a);           // +0x94
};

struct VtB0 {
    u8 pad000[0xB0];
    void (*slotB0)(void* self);                 // +0xB0
};

struct Self {
    void** vt;             // +0x00
    u8 pad04[0x1C - 4];
    Rt* f1C;               // +0x1C
    Rt* f20;               // +0x20
    u8 byte24;             // +0x24
    u8 pad25[0x38 - 0x25];
    Rt* f38;               // +0x38
    u8 byte3C;             // +0x3C
};

struct Arg38C {
    u8 byte0;              // +0x00
    u8 byte1;              // +0x01
    u8 pad02[2];
    u32 f4;                // +0x04
    u8 pad08[0x4C - 8];
    u8 arr4C[4];           // +0x4C
    u8 pad50[0x118 - 0x50];
    u8 byte118;            // +0x118
    u8 byte119;            // +0x119
    u8 pad11A[2];
    u8 arr11C[4];          // +0x11C
};

extern "C" {
void fn_800590E4(void* p);
void fn_800288A4(void* vec, s32 index);
u8 fn_8005A5AC(void* obj, void* meta);
void* fn_8005A8B4(void* arg0);
void fn_80112E94(void* a, void* b);
void fn_8011318C(void* a);
void fn_8011CDF8(void* arg0);
void* fn_1_1FA96C(void* a);
void* fn_1_1FBAFC(void* a);
void fn_1_1FD6F4(void* a, void* b);
void fn_1_1FD7F8(void* a, void* b);
void* fn_1_2031C4(void* a);
extern void* lbl_1_bss_5B5BC;
extern u8 lbl_1_bss_5B5FC[];
extern void* lbl_1_bss_5B608;
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

extern "C" void fn_1_201218(Self* arg0) {
    releaseRef(arg0->f38);
    arg0->f38 = 0;
    *(u32*)(lbl_1_bss_5B5FC + 4) = 0xFFFF;
    *(u32*)(lbl_1_bss_5B5FC + 8) = 0xFFFF;
    releaseRef(arg0->f1C);
    arg0->f1C = 0;
    releaseRef(arg0->f20);
    arg0->f20 = 0;
    arg0->byte24 = 0;
    fn_8011CDF8(arg0);
    List608* list = (List608*)lbl_1_bss_5B608;
    s32 idx = -1;
    for (s32 i = 0; i < list->count8; i++) {
        if (list->items10[i] == arg0) {
            idx = i;
            break;
        }
    }
    if (idx >= 0)
        fn_800288A4(list, idx);
    if (list->count8 == 0) {
        releaseRef((Rt*)list);
        lbl_1_bss_5B608 = 0;
    }
}

extern "C" s32 fn_1_20138C(Self* arg0, Arg38C* arg1) {
    if (arg1->byte0 != 0) {
        void* ctx = fn_8005A8B4(arg0);
        releaseRef(arg0->f1C);
        arg0->f1C = (Rt*)fn_1_1FA96C(ctx);
        Rt* o = arg0->f1C;
        ((Vt80*)o->vt)->slot80(o, (char*)arg1 + 4);
    }
    if (arg1->byte1 != 0) {
        void* ctx = fn_8005A8B4(arg0);
        releaseRef(arg0->f20);
        arg0->f20 = (Rt*)fn_1_2031C4(ctx);
        Rt* o = arg0->f20;
        ((Vt80*)o->vt)->slot8C(o, arg1->arr4C);
        ((VtB0*)o->vt)->slotB0(o);
    }
    fn_80112E94((void*)arg1->f4, arg0);
    arg0->byte24 = 1;
    releaseRef(arg0->f38);
    arg0->f38 = 0;
    arg0->byte3C = 1;
    return 1;
}

extern "C" s32 fn_1_2014F0(Self* arg0, Arg38C* arg1) {
    if (arg1->byte0 != 0) {
        void* ctx = fn_8005A8B4(arg0);
        releaseRef(arg0->f1C);
        arg0->f1C = (Rt*)fn_1_1FA96C(ctx);
        Rt* o = arg0->f1C;
        ((Vt80*)o->vt)->slot80(o, (char*)arg1 + 4);
    }
    if (arg1->byte1 != 0) {
        void* ctx = fn_8005A8B4(arg0);
        releaseRef(arg0->f20);
        arg0->f20 = (Rt*)fn_1_2031C4(ctx);
        Rt* o = arg0->f20;
        ((Vt80*)o->vt)->slot8C(o, arg1->arr4C);
        ((VtB0*)o->vt)->slotB0(o);
    }
    fn_80112E94((void*)arg1->f4, arg0);
    arg0->byte24 = 1;
    if (arg1->byte118 != 0) {
        void* ctx = fn_8005A8B4(arg0);
        releaseRef(arg0->f38);
        arg0->f38 = (Rt*)fn_1_1FBAFC(ctx);
        fn_1_1FD6F4(arg0->f38, arg1->arr11C);
    }
    arg0->byte3C = arg1->byte119;
    return 1;
}

extern "C" s32 fn_1_201680(Self* arg0, u8* arg1) {
    Rt* o = arg0->f38;
    if (o != 0 && arg0->byte24 != 0 && arg0->byte3C != 0) {
        if (*arg1 != 0) {
            fn_1_1FD7F8(o, arg1 + 4);
        } else {
            for (s32 i = ((Vt50*)o->vt)->slot50(o) - 1; i >= 0; i--) {
                ((Vt50*)o->vt)->slot54(o, i);
                fn_8011318C(o);
            }
        }
    }
    return 1;
}

extern "C" s32 fn_1_201734(s32 arg0) {
    if (lbl_1_bss_5B608 != 0) {
        List608* list = (List608*)lbl_1_bss_5B608;
        for (s32 i = 0; i < list->count8; i++) {
            void* item = list->items10[i];
            void* var = 0;
            if (item != 0 && fn_8005A5AC(item, lbl_1_bss_5B5BC) != 0)
                var = item;
            if (var != 0)
                ((Vt80*)*(void***)var)->slot94(var, arg0);
        }
    }
    return 1;
}
