// REL unit .text 0x2038BC..0x204EF8: object graph creation
// (fn_1_2038BC), record build (fn_1_203DB4), byte-swap rebuild
// (fn_1_203E28) and teardown/setters (fn_1_204DB4/fn_1_204E9C/
// fn_1_204EBC). Verified against the retail disassembly (rev4 word
// groups and the full-range reverse in fn_1_203E28; slot 0xA8 takes
// (obj, word)).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

struct Rt { void** vt; u32 rc; };

struct List {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    s32 count8;       // +0x08
    s32 capC;         // +0x0C
    void** items10;   // +0x10
};

struct Self {
    void** vt;        // +0x00
    u8 pad04[0x0C - 4];
    Rt* fC;           // +0x0C
    u8 pad10[0x20 - 0x10];
    u8 byte20;        // +0x20
    u8 pad21[3];
    u32 count24;      // +0x24
    void* arr28;      // +0x28
    u32 f2C;          // +0x2C
    void* f30;        // +0x30
    void* f34;        // +0x34
    Rt* f38;          // +0x38
    Rt* f3C;          // +0x3C
    u8 pad40[0x58 - 0x40];
    void* f58;        // +0x58
    f32 f5C;          // +0x5C
    f32 f60;          // +0x60
    f32 f64;          // +0x64
    Rt* f68;          // +0x68
    f32 f6C;          // +0x6C
    f32 f70;          // +0x70
    u32 f74;          // +0x74
    u32 f78;          // +0x78
    u32 f7C;          // +0x7C
    u32 f80;          // +0x80
    u32 f84;          // +0x84
    u32 f88;          // +0x88
    u8 byte8C;        // +0x8C
    u8 pad8D[0x90 - 0x8D];
    void* f90;        // +0x90
    u8 pad94[0xA4 - 0x94];
    f32 fA4;          // +0xA4
    f32 fA8;          // +0xA8
    u8 padAC[0xC4 - 0xAC];
    void* fC4;        // +0xC4
    u8 padC8[0xD0 - 0xC8];
    void* fD0;        // +0xD0
    u8 padD4[0xEC - 0xD4];
    f32 fEC;          // +0xEC
    f32 fF0;          // +0xF0
    f32 fF4;          // +0xF4
    f32 fF8;          // +0xF8
    u32 fFC;          // +0xFC
    Rt* f104;         // +0x104
    u32 f108;         // +0x108
};

struct Vt74 {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a);        // +0x74
    void (*slot78)(void* self, s32 a);        // +0x78
};

struct Vt58 {
    u8 pad000[0x58];
    void (*slot58)(void* self, s16 a);        // +0x58
};

struct Vt64 {
    u8 pad000[0x64];
    void (*slot64)(void* self, s32 a, s32 b); // +0x64
};

struct Vt80 {
    u8 pad000[0x80];
    void (*slot80)(void* self);               // +0x80
};

struct VtA8 {
    u8 pad000[0xA8];
    void* (*slotA8)(void* self, u32 a);       // +0xA8
};

struct Arg108 {
    void* f0;    // +0x00
    void* f4;    // +0x04
    u32 f8;      // +0x08
    u8 byte9;    // +0x09
    u8 byteA;    // +0x0A
    u8 byteC;    // +0x0C
    u8 byteD;    // +0x0D
    u8 byteE;    // +0x0E
};

extern "C" {
void fn_800590E4(void* p);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800288A4(void* vec, s32 index);
void fn_8005A814(void* self, void* ptr);
void fn_8005B9F8(void* list, Rt* item);
void* fn_8005A8B4(void* self);
Rt* fn_80089F80(void* ctx);
Rt* fn_80089144(void* ctx);
Rt* fn_8008BA80(void* ctx);
Rt* fn_8008C8E0(void* ctx);
Rt* fn_8008CC54(void* ctx);
Rt* fn_800924F0(void* ctx);
Rt* fn_80098284(void* ctx);
Rt* fn_8009ACD8(void* ctx);
Rt* fn_800ACECC(void* ctx);
void* fn_800F5AD0(void* ctx);
void* fn_1_1F71A8(void* ctx);
void fn_1_205334(void* arg0);
void* fn_1_202F24(void* ctx);
void fn_80112E94(void* a, void* b);
void fn_8011CDF8(void* arg0);
void fn_8011CE18(void* arg0, u8 arg1, u32 a, u32 b, u32* c);
extern void* lbl_1_bss_5BE18;
extern u32 lbl_1_bss_5BE1C;
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void keepRef(Rt* o) {
    if (o) o->rc = o->rc + 1;
}

static inline void call74(Rt* o, s32 a) { ((Vt74*)o->vt)->slot74(o, a); }
static inline void call78(Rt* o, s32 a) { ((Vt74*)o->vt)->slot78(o, a); }
static inline void call58(Rt* o, s16 a) { ((Vt58*)o->vt)->slot58(o, a); }

extern "C" s32 fn_1_2038BC(Self* arg0, Arg108* arg1) {
    if (arg1->f0 == 0)
        return 0;
    if (arg1->f4 == 0) {
        Rt* sp2C = (Rt*)fn_800F5AD0(fn_8005A8B4(arg0));
        Rt* sp28 = (Rt*)fn_1_1F71A8(fn_8005A8B4(arg0));
        Rt* sp24 = fn_80089F80(fn_8005A8B4(arg0));
        Rt* sp20 = fn_80089144(fn_8005A8B4(arg0));
        Rt* sp1C = fn_80098284(fn_8005A8B4(arg0));
        Rt* sp18 = fn_8009ACD8(fn_8005A8B4(arg0));
        Rt* sp14 = fn_8008CC54(fn_8005A8B4(arg0));
        Rt* sp10 = fn_8008C8E0(fn_8005A8B4(arg0));
        Rt* spC = fn_800924F0(fn_8005A8B4(arg0));
        Rt* sp8 = fn_8008BA80(fn_8005A8B4(arg0));
        call74(spC, 0);
        call74(sp24, 1);
        call58(sp18, 0);
        call74(sp18, arg1->f8 != 0);
        call58(sp1C, 0);
        call78(sp1C, (s32)arg1->f8);
        keepRef(sp1C);
        releaseRef(arg0->f104);
        arg0->f104 = sp1C;
        call74(sp14, arg1->byteD);
        call74(sp10, arg1->byteC);
        if (arg1->byteE != 0) {
            call74(sp20, 1);
            call78(sp20, 1);
        } else {
            call74(sp20, 4);
            call78(sp20, 5);
        }
        call78(sp8, 0);
        List* list20 = *(List**)((char*)sp2C + 0x20);
        fn_8005B9F8(list20, sp24);
        fn_8005B9F8(list20, sp1C);
        fn_8005B9F8(list20, sp18);
        fn_8005B9F8(list20, sp14);
        fn_8005B9F8(list20, sp10);
        fn_8005B9F8(list20, sp20);
        fn_8005B9F8(list20, spC);
        fn_8005B9F8(list20, sp8);
        ((Vt64*)sp2C->vt)->slot64(sp2C, 0x40, 1);
        fn_80112E94(arg1->f0, sp2C);
        fn_80112E94(sp2C, sp28);
        fn_80112E94(sp28, arg0);
        arg0->f34 = sp28;
        releaseRef(sp8);
        releaseRef(spC);
        releaseRef(sp10);
        releaseRef(sp14);
        releaseRef(sp18);
        releaseRef(sp1C);
        releaseRef(sp20);
        releaseRef(sp24);
        releaseRef(sp28);
        releaseRef(sp2C);
    } else {
        fn_80112E94(arg1->f0, arg0);
        arg0->f34 = arg1->f4;
    }
    return 1;
}

extern "C" void fn_1_203DB4(Self* arg0) {
    for (u32 i = 0; i < arg0->count24; i++) {
        u8* rec28 = (u8*)arg0->arr28 + i * 0x4C;
        u8* rec2C = (u8*)arg0->f2C + i * 0x34;
        *(void**)(rec28 + 0x3C) = rec2C;
        *(void**)(rec2C + 8) = arg0->f68;
        *(f32*)(rec2C + 0x2C) = 0.0f;
        *(f32*)(rec2C + 0x28) = 0.0f;
    }
}

static inline void revRangeBytes(u8* a, u8* b) {
    while (a < b) {
        u8 t = *a;
        *a = *b;
        *b = t;
        a++;
        b--;
    }
}

static inline void rev4(u8* p) {
    u8 t0 = p[0];
    u8 t1 = p[1];
    u8 t2 = p[2];
    u8 t3 = p[3];
    p[0] = t3;
    p[1] = t2;
    p[2] = t1;
    p[3] = t0;
}

extern "C" void fn_1_203E28(Self* arg0, u8 arg1) {
    u8* base = (u8*)arg0;
    if (arg1 == 0) {
        arg0->f58 = base + 0x5C;
        arg0->f90 = base + 0x94;
        arg0->fD0 = base + 0xC4;
        arg0->f7C = 0;
        arg0->arr28 = 0;
    } else if (arg0->byte20 != 0) {
        revRangeBytes(base + 0x58, base + 0xFB);
        static const u16 offs[] = {
            0x5C,0x60,0x64,0x68,0x6C,0x70,0x74,0x78,
            0x80,0x84,0x88,
            0x94,0x98,0x9C,0xA0,0xA4,0xA8,0xAC,0xB0,0xB4,0xB8,0xBC,
            0xC0,0xC4,0xC8,0xCC,
            0xD4,0xD8,0xDC,0xE0,0xE4,0xE8,0xEC,0xF0,0xF4,0xF8
        };
        for (u32 i = 0; i < sizeof(offs)/sizeof(offs[0]); i++)
            rev4(base + offs[i]);
        for (u32 ei = 0; ei < arg0->count24; ei++) {
            u8* rec = (u8*)arg0->arr28 + ei * 0x4C;
            static const u16 roffs[] = {0xC,0x10,0x10,0x18,0x1C,0x1C,0x24,0x28,0x2C,0x30,0x34,0x38,0x40,0x44,0x44};
            for (u32 j = 0; j < sizeof(roffs)/sizeof(roffs[0]); j++)
                rev4(rec + roffs[j]);
        }
        arg0->f58 = base + 0x5C;
        arg0->f90 = base + 0x94;
        arg0->fD0 = base + 0xC4;
        arg0->f58 = base + 0x5C;
        arg0->f90 = base + 0x94;
        arg0->fD0 = base + 0xC4;
        arg0->f7C = 0;
        Rt* t34 = (Rt*)arg0->f34;
        arg0->f2C = (u32)((VtA8*)t34->vt)->slotA8(t34, (u32)arg0->f30);
        ((Vt80*)arg0->vt)->slot80(arg0);
        fn_1_205334(arg0);
        if (arg0->byte8C != 0 && arg0->fC == 0) {
            Rt* sp8 = fn_800ACECC(fn_8005A8B4(arg0));
            f32 mx1 = arg0->f6C;
            if (!(mx1 > arg0->f70))
                mx1 = arg0->f70;
            f32 mx2 = arg0->fA4;
            if (!(mx2 > arg0->fA8))
                mx2 = arg0->fA8;
            f32 v = (((arg0->fF4 / arg0->fF8) + ((arg0->fF4 - arg0->fEC) / arg0->fF0)) * mx2) + mx1;
            *(f32*)((char*)sp8 + 8) = arg0->f5C;
            *(f32*)((char*)sp8 + 0xC) = arg0->f60;
            *(f32*)((char*)sp8 + 0x10) = arg0->f64;
            if (!(v > 5.0f))
                v = 5.0f;
            *(f32*)((char*)sp8 + 0x14) = v;
            keepRef(sp8);
            releaseRef(arg0->fC);
            arg0->fC = sp8;
            releaseRef(sp8);
        }
    } else {
        arg0->f58 = base + 0x5C;
        arg0->f90 = base + 0x94;
        arg0->fD0 = base + 0xC4;
        arg0->f7C = 0;
    }
    u32 counter = lbl_1_bss_5BE1C;
    arg0->f108 = (s32)(counter % 3);
    lbl_1_bss_5BE1C = counter + 1;
    fn_8011CE18(arg0, arg1, counter, counter, &lbl_1_bss_5BE1C);
    ((Vt64*)arg0->vt)->slot64(arg0, 0x40, 1);
    if (lbl_1_bss_5BE18 == 0) {
        fn_8005A8B4(arg0);
        lbl_1_bss_5BE18 = fn_1_202F24(fn_8005A8B4(arg0));
    }
    List* list = (List*)lbl_1_bss_5BE18;
    s32 n = list->count8;
    if (n < list->capC)
        list->count8 = n + 1;
    else
        fn_800282F4(list, n + 1, 4);
    list->items10[n] = arg0;
}

extern "C" void fn_1_204DB4(Self* arg0) {
    if (arg0->arr28 != 0)
        fn_8005A814(arg0, arg0->arr28);
    arg0->f34 = 0;
    fn_8011CDF8(arg0);
    if (lbl_1_bss_5BE18 != 0) {
        List* list = (List*)lbl_1_bss_5BE18;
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
            lbl_1_bss_5BE18 = 0;
        }
    }
}

extern "C" s32 fn_1_204E9C(Self* arg0, void* arg1) {
    if (arg1 != 0)
        arg0->f58 = arg1;
    else
        arg0->f58 = (u8*)arg0 + 0x5C;
    return 1;
}

extern "C" s32 fn_1_204EBC(Self* arg0, void* arg1) {
    if (arg1 != 0)
        arg0->f90 = arg1;
    else
        arg0->f90 = (u8*)arg0 + 0x94;
    return 1;
}
