// REL unit .text 0x1F58E8..0x1F6DC4: teardown (fn_1_1F58E8),
// refresh (fn_1_1F59F8), target setup (fn_1_1F5A48/fn_1_1F5BC8),
// material build (fn_1_1F5D50), pool lookup (fn_1_1F5F68), object
// creation (fn_1_1F6098/fn_1_1F65D8), setup (fn_1_1F689C) and
// phase stamping (fn_1_1F6D4C).
// Verified against the retail disassembly (call arguments taken
// from the asm register setup: slot90 key struct, fn_80097578
// (new, manager, 0), fn_1_1F3788/fn_1_1F3C08 contexts).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt {
    void** vt;   // +0x00
    u32 rc;      // +0x04
};

struct Self {
    void** vt;        // +0x00
    u8 pad04[0x24 - 4];
    u32 f24;          // +0x24
    f32 f28;          // +0x28
    void* f2C;        // +0x2C
    s32 f30;          // +0x30
    void* f34;        // +0x34
    u8 pad38[4];
    u32 f3C;          // +0x3C
    f32 f40;          // +0x40
    f32 f44;          // +0x44
    f32 f48;          // +0x48
    f32 f4C;          // +0x4C
    f32 f50;          // +0x50
    f32 f54;          // +0x54
    f32 f58;          // +0x58
    f32 f5C;          // +0x5C
    f32 f60;          // +0x60
    f32 f64;          // +0x64
    f32 f68;          // +0x68
    f32 f6C;          // +0x6C
    f32 f70;          // +0x70
    Rt* f74;          // +0x74
    u8 pad78[4];
    u32 f7C;          // +0x7C
    f32 f80;          // +0x80
    f32 f84;          // +0x84
    f32 f88;          // +0x88
    f32 f8C;          // +0x8C
    u32 f90;          // +0x90
    Rt* f94;          // +0x94
};

struct Arg {
    void* f0;    // +0x00
    void* f4;    // +0x04
    u32 f8;      // +0x08
    u8 byteC;    // +0x0C
    u8 padD[3];
    s32 f10;     // +0x10
    f32 f14;     // +0x14
    f32 f18;     // +0x18
    f32 f1C;     // +0x1C
    f32 f20;     // +0x20
    u32 f24;     // +0x24
    s32 f28;     // +0x28
    f32 f2C;     // +0x2C
    f32 f30;     // +0x30
    f32 f34;     // +0x34
    f32 f38;     // +0x38
    f32 f3C;     // +0x3C
    f32 f40;     // +0x40
    f32 f44;     // +0x44
    f32 f48;     // +0x48
    f32 f4C;     // +0x4C
    f32 f50;     // +0x50
    f32 f54;     // +0x54
    f32 f58;     // +0x58
    u32 f5C;     // +0x5C
    u32 f60;     // +0x60
    f32 f64;     // +0x64
    f32 f68;     // +0x68
    f32 f6C;     // +0x6C
    f32 f70;     // +0x70
    f32 f74;     // +0x74
    f32 f78;     // +0x78
    f32 f80;     // +0x80
    f32 f84;     // +0x84
    f32 f88;     // +0x88
    f32 f8C;     // +0x8C
    void* f90;   // +0x90
};

struct VtTarget {
    u8 pad000[0x5C];
    s32 (*slot5C)(void* self, s32 i);          // +0x5C
    void (*slot60)(void* self, s32 v);         // +0x60
    u8 pad64[0x70 - 0x64];
    s32 (*slot70)(void* self);                 // +0x70
    u8 pad74[0x78 - 0x74];
    u8 (*slot78)(void* self, void* a);         // +0x78
    u8 pad7C[0x8C - 0x7C];
    void (*slot8C)(void* self);                // +0x8C
    void (*slot90)(void* self, void* key, s32 a, s32 b);  // +0x90
};

struct Vt74 {
    u8 pad000[0x58];
    void (*slot58)(void* self, s16 a);         // +0x58
    u8 pad5C[0x64 - 0x5C];
    void (*slot64)(void* self, s32 a, s32 b);  // +0x64
    u8 pad68[0x74 - 0x68];
    void (*slot74)(void* self, s32 a);         // +0x74
    void (*slot78)(void* self, void* a);       // +0x78
    void (*slot7C)(void* self, void* a);       // +0x7C
};

struct ParamObj {
    void** vt;   // +0x00
    u32 rc;      // +0x04
    s32 f8;      // +0x08
    s32 fC;      // +0x0C
    s32 f10;     // +0x10
    s32 f14;     // +0x14
    s32 f18;     // +0x18
    s32 f1C;     // +0x1C
    s32 f20;     // +0x20
};

struct KeyParam {
    Rt* f0;      // +0x00
    s32 f4;      // +0x04
    s32 f8;      // +0x08
    f32 fC;      // +0x0C
    f32 f10;     // +0x10
    f32 f14;     // +0x14
    u8 f18;      // +0x18
    u8 pad19[3];
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A648(void* self, u32 size);
void fn_8005A814(void* self, void* ptr);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, Rt* item);
Rt* fn_80089144(void* ctx);
Rt* fn_80089F80(void* ctx);
Rt* fn_8008BA80(void* ctx);
Rt* fn_8008C8E0(void* ctx);
Rt* fn_8008CC54(void* ctx);
Rt* fn_800924F0(void* ctx);
void fn_80097578(Rt* a, Rt* b, s32 c);
Rt* fn_80097A64(void* ctx);
Rt* fn_80098284(void* ctx);
Rt* fn_8009ACD8(void* ctx);
Rt* fn_800CC6E4(void* ctx);
void fn_800CDFD8(s32 v);
Rt* fn_800D48C4(void* ctx);
Rt* fn_800F5AD0(void* ctx);
Rt* fn_80111DA8(void* ctx);
void fn_80112E94(void* a, void* b);
void fn_80112FA0(void* self);
Rt* fn_1_1F291C(void* ctx);
Rt* fn_1_1F2C1C(void* ctx);
Rt* fn_1_1F3788(void* ctx);
Rt* fn_1_1F3C08(void* ctx);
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
static inline void call78(Rt* o, void* a) { ((Vt74*)o->vt)->slot78(o, a); }
static inline void call58(Rt* o, s16 a) { ((Vt74*)o->vt)->slot58(o, a); }

extern "C" void fn_1_1F58E8(Self* arg0) {
    if (arg0->f2C != 0) {
        Rt** arr = (Rt**)arg0->f2C;
        for (u32 i = 0; i < arg0->f24; i++)
            releaseRef(arr[i]);
        fn_8005A814(arg0, arg0->f2C);
    }
    if (arg0->f34 != 0)
        fn_8005A814(arg0, arg0->f34);
    if (arg0->f74 != 0) {
        releaseRef(arg0->f74);
        arg0->f74 = 0;
    }
    if (arg0->f94 != 0) {
        releaseRef(arg0->f94);
        arg0->f94 = 0;
    }
    fn_80112FA0(arg0);
}

extern "C" void fn_1_1F59F8(Self* arg0) {
    ((VtTarget*)arg0->f74->vt)->slot8C(arg0->f74);
    ((VtTarget*)arg0->f94->vt)->slot8C(arg0->f94);
}

static inline void initTarget(Arg* arg1, Rt* target, f32 v94, f32 vC8, VtTarget* vt) {
    for (s32 i = 0; i < vt->slot70(target); i++) {
        s32 v = vt->slot5C(target, i);
        fn_800CDFD8(v);
        vt->slot60(target, v);
    }
    f32 v = arg1->f14;
    if (!(v > 0.0001f))
        v = 0.0001f;
    f32 inv = 1.0f / v;
    char* t = (char*)target;
    *(f32*)(t + 0x8C) = 0.0f;
    *(f32*)(t + 0x90) = 0.0f;
    *(f32*)(t + 0x94) = v94;
    *(f32*)(t + 0xC8) = vC8;
    *(f32*)(t + 0xCC) = vC8;
    *(f32*)(t + 0xD0) = 0.0f;
    *(f32*)(t + 0xD4) = 0.0f;
    *(f32*)(t + 0xD8) = 0.0f;
    *(f32*)(t + 0xDC) = 0.0f;
    *(f32*)(t + 0x98) = 1.0f;
    *(f32*)(t + 0x9C) = 1.0f;
    *(f32*)(t + 0xA0) = 1.0f;
    *(f32*)(t + 0xA4) = 1.0f;
    char* m = t + 0x74;
    if (arg1->byteC != 0) {
        f32 nv = -inv;
        *(f32*)(m + 0x34) = nv;
        *(f32*)(m + 0x38) = nv;
        *(f32*)(m + 0x3C) = nv;
        *(f32*)(m + 0x40) = 0.0f;
    } else {
        *(f32*)(m + 0x34) = 0.0f;
        *(f32*)(m + 0x38) = 0.0f;
        *(f32*)(m + 0x3C) = 0.0f;
        *(f32*)(m + 0x40) = -inv;
    }
    *(f32*)(m + 0x44) = 0.0f;
    *(f32*)(m + 0x48) = 0.0f;
    *(f32*)(m + 0x4C) = 0.0f;
    *(f32*)(m + 0x50) = 0.0f;
    *(f32*)(m + 0x6C) = 0.0f;
    *(f32*)(m + 0x70) = 0.0f;
    *(f32*)(m + 0x74) = 1.0f;
    *(f32*)(m + 0x78) = 1.0f;
}

extern "C" s32 fn_1_1F5A48(Self* arg0, Arg* arg1) {
    Rt* target = arg0->f74;
    initTarget(arg1, target, 0.0f, arg1->f50, (VtTarget*)target->vt);
    return 1;
}

extern "C" s32 fn_1_1F5BC8(Self* arg0, Arg* arg1) {
    Rt* target = arg0->f94;
    initTarget(arg1, target, -arg1->f80, arg1->f84, (VtTarget*)target->vt);
    return 1;
}

extern "C" s32 fn_1_1F5D50(Self* arg0, Arg* arg1) {
    KeyParam key;
    Rt* sp8own = 0;
    key.f0 = 0;
    key.f4 = 0;
    key.f8 = 0;
    key.fC = 4.0f;
    key.f10 = 1.0f;
    key.f14 = 10.0f;
    key.f18 = 1;
    void* ctx = fn_8005A8B4(arg0);
    releaseRef(arg0->f94);
    arg0->f94 = fn_1_1F2C1C(ctx);
    ctx = fn_8005A8B4(arg0);
    releaseRef(arg0->f74);
    arg0->f74 = fn_1_1F2C1C(ctx);
    ctx = fn_8005A8B4(arg0);
    releaseRef(sp8own);
    ParamObj* obj = (ParamObj*)fn_800D48C4(ctx);
    obj->f1C = 0;
    obj->f20 = 1;
    obj->f8 = 3;
    obj->fC = 2;
    obj->f18 = 1;
    obj->f10 = 1;
    obj->f14 = 1;
    key.f0 = (Rt*)obj;
    sp8own = (Rt*)obj;
    key.fC = arg1->f14;
    key.f10 = arg1->f1C;
    key.f4 = arg1->f28 * (s32)arg1->f24;
    ((VtTarget*)arg0->f74->vt)->slot90(arg0->f74, &key, 3, 1);
    fn_1_1F5A48(arg0, arg1);
    key.f4 = (s32)arg1->f24 * ((s32)arg1->f5C * (s32)arg1->f60);
    ((VtTarget*)arg0->f94->vt)->slot90(arg0->f94, &key, (s32)arg1->f24, 1);
    fn_1_1F5BC8(arg0, arg1);
    releaseRef(sp8own);
    return 1;
}

extern "C" void fn_1_1F5F68(Rt** out, void* arg1, u32 arg2) {
    Rt* spC = 0;
    Rt* sp8 = 0;
    if (arg2 != 0) {
        sp8 = fn_800CC6E4(arg1);
        if (((VtTarget*)sp8->vt)->slot78(sp8, *(void**)&arg2) != 0) {
            releaseRef(spC);
            spC = fn_80097A64(arg1);
            *(s32*)((char*)spC + 0x3C) = 1;
            fn_80097578(spC, sp8, 0);
        }
        releaseRef(sp8);
    }
    *out = spC;
    keepRef(*out);
    releaseRef(spC);
}

extern "C" void fn_1_1F6098(Rt** out, void* arg1, Arg* arg2) {
    Rt* sp30 = fn_800F5AD0(fn_8005A8B4(arg1));
    Rt* sp2C = fn_80089F80(fn_8005A8B4(arg1));
    Rt* sp28 = fn_80089144(fn_8005A8B4(arg1));
    Rt* sp24 = fn_80098284(fn_8005A8B4(arg1));
    Rt* sp20 = fn_8009ACD8(fn_8005A8B4(arg1));
    Rt* sp1C = fn_8008CC54(fn_8005A8B4(arg1));
    Rt* sp18 = fn_8008C8E0(fn_8005A8B4(arg1));
    Rt* sp14 = fn_800924F0(fn_8005A8B4(arg1));
    Rt* selSrc = (Rt*)arg2->f4;
    Rt* sp10 = fn_8008BA80(fn_8005A8B4(arg1));
    Rt* spC = 0;
    if (selSrc != 0) {
        keepRef(selSrc);
        releaseRef(spC);
        spC = selSrc;
    } else {
        Rt* sp8 = 0;
        fn_1_1F5F68(&sp8, fn_8005A8B4(arg1), arg2->f8);
        keepRef(sp8);
        releaseRef(spC);
        spC = sp8;
        releaseRef(sp8);
    }
    call74(sp14, 0);
    call74(sp2C, 1);
    call58(sp20, 0);
    call74(sp20, spC != 0);
    call58(sp24, 0);
    call78(sp24, spC);
    call74(sp1C, 0);
    call74(sp18, 1);
    if (arg2->byteC != 0) {
        call74(sp28, 1);
        call78(sp28, *(void**)&(s32){1});
    } else {
        call74(sp28, 4);
        call78(sp28, *(void**)&(s32){5});
    }
    call78(sp10, 0);
    void* list = *(void**)((char*)sp30 + 0x20);
    fn_8005B9F8(list, sp2C);
    fn_8005B9F8(list, sp24);
    fn_8005B9F8(list, sp20);
    fn_8005B9F8(list, sp1C);
    fn_8005B9F8(list, sp18);
    fn_8005B9F8(list, sp28);
    fn_8005B9F8(list, sp14);
    fn_8005B9F8(list, sp10);
    ((Vt74*)sp30->vt)->slot64(sp30, 0x40, 1);
    *out = sp30;
    keepRef(*out);
    releaseRef(spC);
    releaseRef(sp10);
    releaseRef(sp14);
    releaseRef(sp18);
    releaseRef(sp1C);
    releaseRef(sp20);
    releaseRef(sp24);
    releaseRef(sp28);
    releaseRef(sp2C);
    releaseRef(sp30);
}

extern "C" s32 fn_1_1F65D8(Self* arg0, Arg* arg1) {
    Rt* sp18 = 0;
    Rt* sp14 = 0;
    Rt* sp10 = 0;
    Rt* spC = 0;
    Rt* sp8 = 0;
    fn_1_1F6098(&sp8, arg0, arg1);
    keepRef(sp8);
    releaseRef(sp18);
    sp18 = sp8;
    releaseRef(sp8);
    releaseRef(spC);
    spC = fn_80111DA8(fn_8005A8B4(arg0));
    releaseRef(sp14);
    sp14 = fn_1_1F291C(fn_8005A8B4(arg0));
    releaseRef(sp10);
    Rt* tmp = fn_1_1F291C(fn_8005A8B4(arg0));
    sp10 = tmp;
    ((Vt74*)sp14->vt)->slot7C(sp14, arg0->f74);
    *(u8*)((char*)sp14 + 0xC) = 1;
    ((Vt74*)tmp->vt)->slot7C(tmp, arg0->f94);
    *(u8*)((char*)sp10 + 0xC) = 1;
    void* list = *(void**)((char*)spC + 0x20);
    fn_8005B9F8(list, sp14);
    fn_8005B9F8(list, sp10);
    fn_80112E94(arg0, spC);
    fn_80112E94(sp18, arg0);
    fn_80112E94(arg1->f0, sp18);
    releaseRef(spC);
    releaseRef(sp10);
    releaseRef(sp14);
    releaseRef(sp18);
    return 1;
}

extern "C" s32 fn_1_1F689C(Self* arg0, Arg* arg1) {
    if (arg0->f2C != 0)
        return 0;
    if (arg1->f24 == 0 || arg1->f5C == 0 || arg1->f28 == 0 || arg1->f60 == 0 || arg1->f0 == 0)
        return 0;
    f32 v = arg1->f18;
    if (!(v > 0.001f))
        v = 0.001f;
    arg0->f28 = v;
    s32 cntA = arg1->f28 > 1 ? arg1->f28 : 1;
    arg0->f3C = (u32)cntA;
    arg0->f50 = arg1->f2C;
    arg0->f54 = arg1->f30;
    arg0->f58 = arg1->f34;
    arg0->f5C = arg1->f38;
    arg0->f40 = arg1->f3C;
    arg0->f44 = arg1->f40;
    arg0->f60 = arg1->f44;
    arg0->f64 = arg1->f48;
    arg0->f68 = arg1->f4C;
    f32 v2 = arg0->f28 - arg1->f20;
    if (!(v2 > 0.001f))
        v2 = 0.001f;
    arg0->f6C = v2;
    arg0->f70 = arg1->f20;
    f32 vf2 = arg1->f40;
    if (!(vf2 > 0.0001f))
        vf2 = 0.0001f;
    arg0->f48 = (arg1->f54 / vf2) / (f32)arg0->f3C;
    f32 v13 = arg1->f58;
    if (!(v13 < 1.0f))
        v13 = 1.0f;
    arg0->f4C = (1.0f - v13) / (f32)arg0->f3C;
    s32 cntB = (s32)arg1->f5C > 1 ? (s32)arg1->f5C : 1;
    arg0->f90 = (u32)cntB;
    s32 cntC = (s32)arg1->f60 > 1 ? (s32)arg1->f60 : 1;
    arg0->f7C = (u32)cntC;
    arg0->f80 = arg1->f74;
    arg0->f84 = arg1->f78;
    f32 vf22 = arg1->f78;
    if (!(vf22 > 0.0001f))
        vf22 = 0.0001f;
    arg0->f88 = (arg1->f88 / vf22) / (f32)arg0->f7C;
    f32 v14 = arg1->f8C;
    if (!(v14 < 1.0f))
        v14 = 1.0f;
    arg0->f8C = (1.0f - v14) / (f32)arg0->f7C;
    s32 cntD = arg1->f10 > 1 ? arg1->f10 : 1;
    arg0->f30 = cntD * cntD;
    arg0->f34 = fn_8005A648(arg0, (u32)arg0->f30 * 0x10);
    f32 inv = 1.0f / (f32)cntD;
    f32* grid = (f32*)arg0->f34;
    for (s32 row = 0; row < cntD; row++) {
        f32 frow = inv * (f32)row;
        for (s32 col = 0; col < cntD; col++) {
            s32 idx = (col + row * cntD) * 4;
            grid[idx + 0] = inv * (f32)col;
            grid[idx + 1] = frow;
            grid[idx + 2] = inv * (f32)(col + 1);
            grid[idx + 3] = inv * (f32)(row + 1);
        }
    }
    fn_1_1F5D50(arg0, arg1);
    Rt* keep74 = arg0->f74;
    Rt* keep94 = arg0->f94;
    void* keep90 = arg1->f90;
    arg0->f24 = arg1->f24;
    arg0->f2C = fn_8005A648(arg0, arg0->f24 * 4);
    Rt** arr = (Rt**)arg0->f2C;
    for (u32 i = 0; i < arg0->f24; i++) {
        Rt* item = fn_1_1F3788(fn_8005A8B4(arg0));
        arr[i] = item;
        *(void**)((char*)item + 0x10) = arg0;
        *(void**)((char*)item + 0x14) = keep74;
        *(void**)((char*)item + 0x30) = keep90;
        Rt* oldC = *(Rt**)((char*)item + 0xC);
        void* ctx2 = fn_8005A8B4(item);
        releaseRef(oldC);
        Rt* newC = fn_1_1F3C08(ctx2);
        *(Rt**)((char*)item + 0xC) = newC;
        *(void**)((char*)newC + 8) = arg0;
        *(void**)((char*)newC + 0xC) = keep94;
    }
    fn_1_1F65D8(arg0, arg1);
    return 1;
}

extern "C" s32 fn_1_1F6D4C(Self* arg0, s8 arg1) {
    f32 step = arg0->f28 / (f32)arg0->f24;
    f32 vf = 0.0f;
    Rt** arr = (Rt**)arg0->f2C;
    for (u32 i = 0; i < arg0->f24; i++) {
        Rt* item = arr[i];
        *(s8*)((char*)item + 0x18) = arg1;
        *(f32*)((char*)item + 8) = vf;
        vf += step;
    }
    return 1;
}
