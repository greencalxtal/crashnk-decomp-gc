// REL unit .text 0x200B2C..0x200FBC: registration into the
// lbl_1_bss_5B608 list (fn_1_200B2C), removal (fn_1_200BE0), the
// gated slot 0x80/0x8C/0xB0 setup (fn_1_200D24) and the timer toggle
// (fn_1_200E50). Verified against the retail disassembly (the
// fn_1_200E50 compare is f30 >= f2C via cror eq,gt,eq, not equality;
// fn_8011CE18/fn_8005A8B4 take arg0).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt { void** vt; u32 rc; };

struct List608 {
    void** vt;           // +0x00
    u32 rc;              // +0x04
    s32 count8;          // +0x08
    s32 capC;            // +0x0C
    void** items10;      // +0x10
};

struct Vt64 {
    u8 pad000[0x64];
    void (*slot64)(void* self, s32 a, s32 b);       // +0x64
};

struct Vt80 {
    u8 pad000[0x80];
    void (*slot80)(void* self, void* a);            // +0x80
    void (*slot84)(void* self, void* a);            // +0x84
    u8 pad88[0x8C - 0x88];
    void (*slot8C)(void* self, void* a);            // +0x8C
};

struct VtB0 {
    u8 pad000[0xB0];
    void (*slotB0)(void* self);                     // +0xB0
    void (*slotB4)(void* self);                     // +0xB4
};

struct Vt2C {
    u8 pad000[0x2C];
    u32 (*slot2C)(void* self);                      // +0x2C
};

struct Self {
    void** vt;             // +0x00
    u8 pad04[0x1C - 4];
    Rt* f1C;               // +0x1C
    Rt* f20;               // +0x20
    u8 byte24;             // +0x24
    u8 pad25[0x2C - 0x25];
    f32 f2C;               // +0x2C
    f32 f30;               // +0x30
    u8 byte34;             // +0x34
};

struct ArgD24 {
    u8 byte0;              // +0x00
    u8 byte1;              // +0x01
    u8 pad02[2];
    u32 f4;                // +0x04
    u8 pad08[0x4C - 8];
    u8 arr4C[4];           // +0x4C (passed by address)
};

extern "C" {
void fn_800590E4(void* p);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800288A4(void* vec, s32 index);
void* fn_8005A8B4(void* arg0);
void fn_80112E94(void* a, void* b);
void fn_8011CDF8(void* arg0);
void fn_8011CE18(void* arg0);
void* fn_1_1FA96C(void* a);
void* fn_1_1FFDEC();
void* fn_1_2031C4(void* a);
extern void* lbl_1_bss_5B608;
extern u8 lbl_1_bss_5B5FC[];
extern f32 lbl_1_rodata_175AC;
extern f32 lbl_1_rodata_175A8;
extern f32 lbl_1_rodata_175B8;
extern f32 lbl_1_rodata_175B4;
extern f32 lbl_1_rodata_175B0;
extern f32 lbl_1_rodata_175BC;
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

extern "C" void fn_1_200B2C(Self* arg0) {
    fn_8011CE18(arg0);
    ((Vt64*)arg0->vt)->slot64(arg0, 0x40, 1);
    if (lbl_1_bss_5B608 == 0) {
        fn_8005A8B4(arg0);
        lbl_1_bss_5B608 = fn_1_1FFDEC();
    }
    List608* list = (List608*)lbl_1_bss_5B608;
    s32 n = list->count8;
    if (n < list->capC)
        list->count8 = n + 1;
    else
        fn_800282F4(list, n + 1, 4);
    list->items10[n] = arg0;
}

extern "C" void fn_1_200BE0(Self* arg0) {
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

extern "C" s32 fn_1_200D24(Self* arg0, ArgD24* arg1) {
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
    return 1;
}

extern "C" s32 fn_1_200E50(Self* arg0, f32 farg0) {
    if (arg0->f20 != 0) {
        arg0->f30 = arg0->f30 + farg0;
        if (!(arg0->f30 < arg0->f2C)) {
            Rt* o = arg0->f20;
            if (arg0->byte34 == 1) {
                ((VtB0*)o->vt)->slotB4(o);
                f32 rnd = (f32)(((Vt2C*)*(void***)lbl_1_bss_5B5FC)->slot2C(lbl_1_bss_5B5FC)) / lbl_1_rodata_175B0;
                arg0->f2C = lbl_1_rodata_175AC * rnd + lbl_1_rodata_175A8;
            } else {
                ((VtB0*)o->vt)->slotB0(o);
                f32 rnd = (f32)(((Vt2C*)*(void***)lbl_1_bss_5B5FC)->slot2C(lbl_1_bss_5B5FC)) / lbl_1_rodata_175B0;
                arg0->f2C = lbl_1_rodata_175B8 * rnd + lbl_1_rodata_175B4;
            }
            arg0->f30 = lbl_1_rodata_175BC;
            arg0->byte34 = (arg0->byte34 == 0);
        }
    }
    return 1;
}
