// REL unit .text 0x20CA74..0x20D144: pair creation/registration
// (fn_1_20CA74), the indexed keepRef accessor (fn_1_20CE34), pair
// teardown (fn_1_20CE60) and the two slot78 setters
// (fn_1_20CFA4/fn_1_20D02C). Verified against the retail
// disassembly (fn_8002878C takes (sp14, global count, global items);
// slot 0x58 on the fn_8009A3FC objects takes (obj, idx, 1, 3)).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

struct Rt { void** vt; u32 rc; };

struct List {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    s32 count8;       // +0x08
    s32 capC;         // +0x0C
    void** items10;   // +0x10
};

struct Glob730 {
    u8 pad00[0x58];
    u32 f58;          // +0x58
    u8 pad5C[4];      // +0x5C
    u32 f60;          // +0x60
};

struct Vt58x {
    u8 pad000[0x58];
    void (*slot58)(void* self, s16 a, s32 b, s32 c);  // +0x58
};

struct Vt58 {
    u8 pad000[0x58];
    void (*slot58)(void* self, s16 a);                // +0x58
};

struct Vt54 {
    u8 pad000[0x54];
    void (*slot54)(void* self, void* a, void* b, s32 c); // +0x54
};

struct Vt78 {
    u8 pad000[0x78];
    void (*slot78)(void* self, void* a);              // +0x78
};

struct Vt9C {
    u8 pad000[0x9C];
    void (*slot9C)(void* self, s32 a);                // +0x9C
    u8 padA0[0xA4 - 0xA0];
    void (*slotA4)(void* self, void* a);              // +0xA4
};

struct CreatedA {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    u8 pad08[0x50 - 8];
    s16 f50;          // +0x50
    u8 byte52;        // +0x52
};

struct Self {
    void** vt;        // +0x00
    u8 pad04[0x24 - 4];
    Rt* f24;          // +0x24 (slot54 object, field view below)
    u8 pad28[0x34 - 0x28];
    Rt* f34;          // +0x34
    Rt* f38;          // +0x38
    Rt* f3C;          // +0x3C
    Rt* a40;          // +0x40
    Rt* a44;          // +0x44
    Rt* b48;          // +0x48
    Rt* b4C;          // +0x4C
};

extern "C" {
void fn_800590E4(void* p);
void fn_8002878C(void* vec, s32 n, void** items);
void fn_8005B9F8(void* list, Rt* item);
void fn_80112FA0(void* arg0);
void fn_801252E8(void* arg0);
void fn_80127380(void* arg0, s32 a, s32 b);
void* fn_8008829C(u32 pool);
Rt* fn_80098284(u32 pool);
Rt* fn_8009A3FC(u32 pool);
Rt* fn_801357EC(u32 pool);
void fn_1_20C554(void* arg0, s32 arg1);
extern Rt* lbl_1_bss_5CDAC;
extern Glob730* lbl_1_bss_730;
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

static inline void appendToList(List* list, Rt* item) {
    fn_8005B9F8(list, item);
}

extern "C" void fn_1_20CE34(Rt** out, u8* holder, s32 idx) {
    Rt* v = *(Rt**)(holder + idx * 4 + 0x68);
    *out = v;
    keepRef(v);
}

extern "C" void fn_1_20CA74(Self* arg0, u8 arg1) {
    fn_801252E8(arg0);
    u32 var = lbl_1_bss_730->f60;
    if (var == 0)
        var = lbl_1_bss_730->f58;
    Rt* a[2];
    Rt* b[2];
    a[0] = arg0->a40; a[1] = arg0->a44;
    b[0] = arg0->b48; b[1] = arg0->b4C;
    for (s32 i = 0; i < 2; i++) {
        releaseRef(a[i]);
        CreatedA* ca = (CreatedA*)fn_8009A3FC(var);
        a[i] = (Rt*)ca;
        ca->f50 = 3;
        ca->byte52 = 1;
        ((Vt58x*)ca->vt)->slot58(ca, (s16)(i + 1), 1, 3);
        releaseRef(b[i]);
        b[i] = fn_80098284(var);
        ((Vt58*)b[i]->vt)->slot58(b[i], (s16)(i + 1));
    }
    arg0->a40 = a[0]; arg0->a44 = a[1];
    arg0->b48 = b[0]; arg0->b4C = b[1];
    releaseRef(arg0->f3C);
    arg0->f3C = fn_80098284(var);
    ((Vt58*)arg0->f3C->vt)->slot58(arg0->f3C, 0);
    Rt* sp14 = (Rt*)fn_8008829C(var);
    List* global = (List*)lbl_1_bss_5CDAC;
    for (s32 i = 0; i < global->count8; i++)
        keepRef((Rt*)global->items10[i]);
    fn_8002878C(sp14, global->count8, global->items10);
    appendToList((List*)sp14, arg0->f3C);
    for (s32 i = 0; i < 2; i++) {
        appendToList((List*)sp14, a[i]);
        appendToList((List*)sp14, b[i]);
    }
    if (arg1 != 0) {
        Rt* o = arg0->f24;
        ((Vt54*)o->vt)->slot54(o, sp14, sp14, 0);
    } else {
        Rt* tmp = (Rt*)fn_801357EC(var);
        ((Vt54*)tmp->vt)->slot54(tmp, sp14, sp14, 0);
        ((Vt9C*)arg0->vt)->slotA4(arg0, tmp);
        releaseRef(tmp);
    }
    fn_80127380(arg0, 0, 1);
    ((Vt9C*)arg0->vt)->slot9C(arg0, 0);
    if (arg1 != 0) {
        fn_1_20C554(arg0->f38, 3);
        Rt* spC;
        fn_1_20CE34(&spC, (u8*)arg0->f38, 0);
        releaseRef(spC);
        ((Vt78*)b[0]->vt)->slot78(b[0], spC);
        Rt* sp8;
        fn_1_20CE34(&sp8, (u8*)arg0->f38, 1);
        releaseRef(sp8);
        ((Vt78*)b[1]->vt)->slot78(b[1], sp8);
        ((Vt78*)arg0->f3C->vt)->slot78(arg0->f3C, arg0->f34);
    }
    releaseRef(sp14);
}

extern "C" void fn_1_20CE60(Self* arg0) {
    Rt* a[2];
    Rt* b[2];
    a[0] = arg0->a40; a[1] = arg0->a44;
    b[0] = arg0->b48; b[1] = arg0->b4C;
    for (s32 i = 0; i < 2; i++) {
        releaseRef(a[i]);
        a[i] = 0;
        releaseRef(b[i]);
        b[i] = 0;
    }
    arg0->a40 = a[0]; arg0->a44 = a[1];
    arg0->b48 = b[0]; arg0->b4C = b[1];
    releaseRef(arg0->f3C);
    arg0->f3C = 0;
    releaseRef(arg0->f38);
    arg0->f38 = 0;
    releaseRef(arg0->f34);
    arg0->f34 = 0;
    fn_80112FA0(arg0);
}

extern "C" void fn_1_20CFA4(Self* arg0, Rt* arg1) {
    keepRef(arg1);
    releaseRef(arg0->f34);
    arg0->f34 = arg1;
    ((Vt78*)arg0->f3C->vt)->slot78(arg0->f3C, arg1);
}

extern "C" void fn_1_20D02C(Self* arg0, Rt* arg1) {
    keepRef(arg1);
    releaseRef(arg0->f38);
    arg0->f38 = arg1;
    Rt* spC;
    fn_1_20CE34(&spC, (u8*)arg1, 0);
    ((Vt78*)arg0->b48->vt)->slot78(arg0->b48, spC);
    releaseRef(spC);
    Rt* sp8;
    fn_1_20CE34(&sp8, (u8*)arg1, 1);
    ((Vt78*)arg0->b4C->vt)->slot78(arg0->b4C, sp8);
    releaseRef(sp8);
}
