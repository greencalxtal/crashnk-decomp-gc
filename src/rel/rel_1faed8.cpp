// REL unit .text 0x1FAED8..0x1FB9FC: object graph creation
// (fn_1_1FAED8), bucket dispatch (fn_1_1FB328), setup (fn_1_1FB4D0),
// register/teardown (fn_1_1FB714/fn_1_1FB8D4) and the slot 0x88
// forwarder (fn_1_1FB9B4). Verified against the retail disassembly
// (factory helpers take the fn_8005A8B4(arg0) result; slot 0xA8
// takes (self, word); the fn_1_1FB328 length test is <= 16900.0f
// via cror eq,lt,eq hidden by the m2c draft).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed long long s64;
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

struct Vec3 {
    f32 x;   // +0x00
    f32 y;   // +0x04
    f32 z;   // +0x08
};

struct ChunkElem {
    s32 f0;    // +0x00
    f32 f4;    // +0x04
    s32 f8;    // +0x08 (word, chunk elem base)
    f32 fC;    // +0x0C
    f32 f10;   // +0x10
    f32 f14;   // +0x14
    f32 f18;   // +0x18
    f32 f1C;   // +0x1C
    f32 f20;   // +0x20
    f32 f24;   // +0x24
    f32 f28;   // +0x28
    u32 f2C;   // +0x2C
    u32 f30;   // +0x30
};

struct Self {
    void** vt;        // +0x00
    u8 pad04[0x0C - 4];
    Rt* fC;           // +0x0C
    u8 pad10[0x1C - 0x10];
    ChunkElem* f1C;   // +0x1C
    f32 f20;          // +0x20
    f32 f24;          // +0x24
    f32 f28;          // +0x28
    s32 f2C;          // +0x2C
    s32* arr30;       // +0x30 (ctx via fn_1_1F9B34 table, typed below)
    u32 f34;          // +0x34
    s32* f38;         // +0x38
    f32 f3C;          // +0x3C
    u8 byte40;        // +0x40
    u8 pad41[0x4C - 0x41];
    u32 f4C;          // +0x4C
    u8* f50;          // +0x50
};

struct KeyTable {
    void** vt;        // +0x00
    u8 pad04[0x20 - 4];
    u8 pad20[0x2C - 0x20];
    u32 f2C;          // +0x2C
    u32 count30;      // +0x30
    void* arr34;      // +0x34
    void* f38;        // +0x38
    u32 f3C;          // +0x3C
};

struct ArgED8 {
    void* f0;    // +0x00
    void* f4;    // +0x04
    u32 f8;      // +0x08
    u8 byteC;    // +0x0C
    u8 byteD;    // +0x0D
    u8 byteE;    // +0x0E
};

struct Arg4D0 {
    u8 pad00[0x10];
    f32 f10;   // +0x10
    f32 f14;   // +0x14
    f32 f18;   // +0x18
    f32 f1C;   // +0x1C
    f32 f20;   // +0x20
    f32 f24;   // +0x24
    f32 f28;   // +0x28
    f32 f2C;   // +0x2C
    f32 f30;   // +0x30
    u32 f34;   // +0x34
    u8 pad38[4];   // +0x38
    void* arr3C; // +0x3C
    f32 f40;   // +0x40
    Rt* f44;   // +0x44
};

struct Vt58 {
    u8 pad000[0x58];
    void (*slot58)(void* self, s16 a);                    // +0x58
};

struct Vt64 {
    u8 pad000[0x64];
    void (*slot64)(void* self, s32 a, s32 b);             // +0x64
};

struct Vt74 {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a);                    // +0x74
    void (*slot78)(void* self, s32 a);                    // +0x78
};

struct VtA4 {
    u8 pad000[0xA4];
    s32 (*slotA4)(void* self, void* a);            // +0xA4
    void* (*slotA8)(void* self, u32 a);            // +0xA8
};

struct Vt88 {
    u8 pad000[0x88];
    s32 (*slot88)(void* self, s32 a);                     // +0x88
};

struct Vt5C {
    u8 pad000[0x5C];
    s64 (*slot5C)(void* self);                            // +0x5C
};

struct Holder590 {
    u8 pad00[8];
    u32 f8;   // +0x08
};

struct Ctx34 {
    u8 pad00[0x10];
    void* f10Holder;  // +0x10
    u8 pad14[0x30 - 0x14];
    s32 f30;          // +0x30 (unused here)
};

extern "C" {
void fn_800590E4(void* p);
void fn_8005B9F8(void* list, Rt* item);
void fn_800288A4(void* vec, s32 index);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_8005A814(void* self, void* ptr);
void* fn_8005A648(void* self, u32 size);
void* fn_8005A8B4(void* self);
void* fn_800F5AD0(void* ctx);
Rt* fn_80089F80(void* ctx);
Rt* fn_80089144(void* ctx);
Rt* fn_80098284(void* ctx);
Rt* fn_8009ACD8(void* ctx);
Rt* fn_8008CC54(void* ctx);
Rt* fn_8008C8E0(void* ctx);
Rt* fn_800924F0(void* ctx);
Rt* fn_800ACECC(void* ctx);
void* fn_1_1F71A8(void* ctx);
void* fn_1_1FA6BC(void* ctx);
s32 fn_1_1F9B34(void* table, u32 n, void* keys, s32* out);
s32 fn_1_1F9FBC(void* table, u32 n);
void fn_800AD8E4(f32* dst, f32* src, f32* src2);
void fn_80112E94(void* a, void* b);
void fn_8011CDF8(void* arg0);
void fn_8011CE18(void* arg0, u8 arg1);
f32 __cvt_sll_flt(s64 v);
extern void* lbl_1_bss_5A5B0;
extern Holder590* lbl_80239590;
extern f32 lbl_1_data_2C810;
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

extern "C" u8 fn_1_1FAED8(Self* arg0, ArgED8* arg1) {
    if (arg1->f0 == 0)
        return 0;
    if (arg1->f4 == 0) {
        Rt* sp28 = (Rt*)fn_800F5AD0(fn_8005A8B4(arg0));
        Rt* sp24 = (Rt*)fn_1_1F71A8(fn_8005A8B4(arg0));
        Rt* sp20 = fn_80089F80(fn_8005A8B4(arg0));
        Rt* sp1C = fn_80089144(fn_8005A8B4(arg0));
        Rt* sp18 = fn_80098284(fn_8005A8B4(arg0));
        Rt* sp14 = fn_8009ACD8(fn_8005A8B4(arg0));
        Rt* sp10 = fn_8008CC54(fn_8005A8B4(arg0));
        Rt* spC = fn_8008C8E0(fn_8005A8B4(arg0));
        Rt* sp8 = fn_800924F0(fn_8005A8B4(arg0));
        call74(sp8, 0);
        call74(sp20, 1);
        call58(sp14, 0);
        call74(sp14, arg1->f8 != 0);
        call58(sp18, 0);
        call78(sp18, (s32)arg1->f8);
        call74(sp10, arg1->byteD);
        call74(spC, arg1->byteC);
        if (arg1->byteE != 0) {
            call74(sp1C, 1);
            call78(sp1C, 1);
        } else {
            call74(sp1C, 4);
            call78(sp1C, 5);
        }
        List* list20 = *(List**)((char*)sp28 + 0x20);
        fn_8005B9F8(list20, sp20);
        fn_8005B9F8(list20, sp18);
        fn_8005B9F8(list20, sp14);
        fn_8005B9F8(list20, sp10);
        fn_8005B9F8(list20, spC);
        fn_8005B9F8(list20, sp1C);
        fn_8005B9F8(list20, sp8);
        ((Vt64*)sp28->vt)->slot64(sp28, 0x40, 1);
        fn_80112E94(arg1->f0, sp28);
        fn_80112E94(sp28, sp24);
        fn_80112E94(sp24, arg0);
        arg0->arr30 = (s32*)sp24;
        releaseRef(sp8);
        releaseRef(spC);
        releaseRef(sp10);
        releaseRef(sp14);
        releaseRef(sp18);
        releaseRef(sp1C);
        releaseRef(sp20);
        releaseRef(sp24);
        releaseRef(sp28);
    } else {
        fn_80112E94(arg1->f0, arg0);
        arg0->arr30 = (s32*)arg1->f4;
    }
    return 1;
}

struct Self328 {
    void** vt;        // +0x00
    u8 pad04[0x1C - 4];
    ChunkElem* f1C;   // +0x1C
    f32 vec20[3];     // +0x20
    s32 f2C;          // +0x2C
    void* f30;        // +0x30
    u32 f34;          // +0x34
    s32* f38;         // +0x38
    f32 f3C;          // +0x3C
    u8 byte40;        // +0x40
    u8 pad41[0x4C - 0x41];
    u32 f4C;          // +0x4C
    u8* f50;          // +0x50
};

struct Ctx328 {
    u8 pad00[0x10];
    void* f10Holder;  // +0x10
    u8 pad14[0x44 - 0x14];
    s32* arr44;       // +0x44
};

extern "C" s32 fn_1_1FB328(Self328* arg0, void* arg1) {
    if (arg0->byte40 != 0 && arg0->f2C >= 0) {
        Ctx328* ctx = *(Ctx328**)((char*)arg1 + 0x34);
        s32* arr44 = *(s32**)((char*)ctx + 0x44);
        void** buckets = *(void***)((char*)ctx->f10Holder + 0x10);
        void* chunk = buckets[arr44[lbl_80239590->f8]];
        s32* citems = *(s32**)((char*)chunk + 0x10);
        s32 cidx = *(s32*)((char*)chunk + 0x18);
        s32* var5;
        if (cidx >= 0) {
            var5 = (s32*)citems[cidx];
        } else if (*(s32*)((char*)chunk + 8) != 0) {
            var5 = (s32*)citems[*(s32*)((char*)chunk + 8) - 1];
        } else {
            var5 = *(s32**)((char*)chunk + 0x14);
        }
        fn_800AD8E4((f32*)((char*)arg0->f1C + 0xC), arg0->vec20, (f32*)((char*)var5 + 0xC));
        f32 len2 = arg0->f1C->fC * arg0->f1C->fC + arg0->f1C->f10 * arg0->f1C->f10 + arg0->f1C->f14 * arg0->f1C->f14;
        if (!(len2 > lbl_1_data_2C810)) {
            s64 stamp = ((Vt5C*)*(void***)arg1)->slot5C(arg1);
            s32 t = (s32)(0.001f * (f32)(stamp / 1000000) * arg0->f3C);
            u32 at = t < 0 ? (u32)(-(s32)t) : (u32)t;
            arg0->f1C->f8 = arg0->f38[at % arg0->f34];
        }
        Self* ctx2 = (Self*)arg0->f30;
        *(Rt**)((char*)ctx2->f50 + ctx2->f4C * 0x10 + 0xC) = (Rt*)arg0->f1C;
        ctx2->f4C = ctx2->f4C + 1;
    }
    return 1;
}

extern "C" s32 fn_1_1FB4D0(Self* arg0, Arg4D0* arg1) {
    if (fn_1_1FAED8(arg0, (ArgED8*)arg1) == 0)
        return 0;
    KeyTable* table = (KeyTable*)arg0->arr30;
    table->f3C = 1;
    arg0->f3C = 1.0f / arg1->f40;
    arg0->f34 = arg1->f34;
    arg0->f38 = (s32*)fn_8005A648(arg0, arg0->f34 * 4);
    fn_1_1F9B34(table, arg0->f34, arg1->arr3C, arg0->f38);
    arg0->f1C = (ChunkElem*)fn_1_1F9FBC(table, 1);
    arg0->f2C = ((VtA4*)table->vt)->slotA4(table, arg0->f1C);
    arg0->f20 = arg1->f10;
    arg0->f24 = arg1->f14;
    arg0->f28 = arg1->f18;
    arg0->f1C->f8 = arg0->f38[0];
    arg0->f1C->f18 = arg1->f1C;
    arg0->f1C->f1C = arg1->f20;
    arg0->f1C->f20 = arg1->f24;
    arg0->f1C->f24 = arg1->f28;
    arg0->f1C->f28 = arg1->f2C;
    arg0->f1C->f2C = arg1->f30;
    arg0->f1C->f30 = arg1->f34;
    if (arg1->f44 != 0) {
        keepRef(arg1->f44);
        releaseRef(arg0->fC);
        arg0->fC = arg1->f44;
    }
    if (arg0->fC == 0) {
        Rt* sp8 = fn_800ACECC(fn_8005A8B4(arg0));
        *(f32*)((char*)sp8 + 8) = arg0->f20;
        *(f32*)((char*)sp8 + 0xC) = arg0->f24;
        *(f32*)((char*)sp8 + 0x10) = arg0->f28;
        f32 mx = arg0->f1C->f18;
        if (!(mx > arg0->f1C->f1C))
            mx = arg0->f1C->f1C;
        *(f32*)((char*)sp8 + 0x14) = mx;
        keepRef(sp8);
        releaseRef(arg0->fC);
        arg0->fC = sp8;
        releaseRef(sp8);
    }
    return 1;
}

extern "C" void fn_1_1FB714(Self* arg0, u8 arg1) {
    arg0->f1C = 0;
    if (arg1 != 0) {
        if (arg0->f2C >= 0) {
            KeyTable* table = (KeyTable*)arg0->arr30;
            arg0->f1C = (ChunkElem*)((VtA4*)table->vt)->slotA8(table, (u32)arg0->f2C);
            *(u32*)((char*)table + 0x3C) = 1;
        }
        if (arg0->fC == 0) {
            Rt* sp8 = fn_800ACECC(fn_8005A8B4(arg0));
            *(f32*)((char*)sp8 + 8) = arg0->f20;
            *(f32*)((char*)sp8 + 0xC) = arg0->f24;
            *(f32*)((char*)sp8 + 0x10) = arg0->f28;
            f32 mx = arg0->f1C->f18;
            if (!(mx > arg0->f1C->f1C))
                mx = arg0->f1C->f1C;
            *(f32*)((char*)sp8 + 0x14) = mx;
            keepRef(sp8);
            releaseRef(arg0->fC);
            arg0->fC = sp8;
            releaseRef(sp8);
        }
    }
    fn_8011CE18(arg0, arg1);
    ((Vt64*)arg0->vt)->slot64(arg0, 0x40, 1);
    if (lbl_1_bss_5A5B0 == 0) {
        fn_8005A8B4(arg0);
        lbl_1_bss_5A5B0 = fn_1_1FA6BC(fn_8005A8B4(arg0));
    }
    List* list = (List*)lbl_1_bss_5A5B0;
    s32 n = list->count8;
    if (n < list->capC)
        list->count8 = n + 1;
    else
        fn_800282F4(list, n + 1, 4);
    list->items10[n] = arg0;
}

extern "C" void fn_1_1FB8D4(Self* arg0) {
    arg0->arr30 = 0;
    if (arg0->f38 != 0)
        fn_8005A814(arg0, arg0->f38);
    fn_8011CDF8(arg0);
    List* list = (List*)lbl_1_bss_5A5B0;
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
        lbl_1_bss_5A5B0 = 0;
    }
}

extern "C" s32 fn_1_1FB9B4(s32 arg0, void* arg1) {
    return ((Vt88*)*(void***)arg1)->slot88(arg1, arg0);
}
