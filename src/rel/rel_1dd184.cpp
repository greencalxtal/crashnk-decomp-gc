// REL unit .text 0x1DD184..0x1DDBF4: build a quad-strip mesh and assemble
// the rain/smoke object graph.
// fn_1_1DD184(obj, count): for each group of six vertices, fills a Vec4
// through obj+0xC's slots +0x68/+0x98/+0xBC with the corner pattern
// (0,0),(1,0),(1,1),(1,1),(0,1),(0,0), then fn_1_1E933C(obj, -1).
// fn_1_1DD470(out0, arg1, out2): brackets fn_8005A8B4, takes
// fn_80111DA8's object, derives flags in a stack word (the retail store
// sequence), calls the fn_1_1E8B78 object's slot74/slot90, appends it to
// the +0x20 list, runs fn_1_1DD184 with arg1+0x3C*6 vertices and returns
// both objects through the out-pointers (counted locals).
// fn_1_1DD610(out, arg1, src): builds the sp24 container from
// fn_800F5AD0, conditionally appending factory objects gated on src's
// +0x24 mask bits against +0x28 (fn_80089F80/924F0/8BA80/9ACD8/8CC54),
// plus fn_80098284 and fn_8008A778 unconditionally, then slot64(0x40,1).
// fn_1_1DDA18(arg0, arg1): wires DD610's output and DD470's two outputs
// through fn_80112E94 and returns 1. Type/member names are placeholders.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Vec4 {
    f32 x, y, z, w;
};

struct MeshVt {
    u8 pad00[0x68];
    void (*slot68)(void* self, s32 idx, void* out);  // +0x68
    u8 pad6C[0x98 - 0x6C];
    void (*slot98)(void* self, s32 idx, s32 val);    // +0x98
    u8 pad9C[0xBC - 0x9C];
    void (*slotBC)(void* self, s32 a, s32 idx, Vec4* v);  // +0xBC
};

struct MeshObj {
    u8 pad00[0x0C];
    void* meshC;      // +0x0C
};

struct FlagsVt {
    u8 pad00[0x74];
    void (*slot74)(void* self, void* flags, s32 n, s32 a, s32 b, s32 c, s32 d);  // +0x74
    u8 pad78[0x90 - 0x78];
    void (*slot90)(void* self, s32 a, s32 b, s32 c);  // +0x90
};

struct Holder20 {
    u8 pad00[0x20];
    void* list20;     // +0x20
};

struct Src610 {
    u8 pad00[0x24];
    u32 mask24;       // +0x24
    u32 value28;      // +0x28
};

struct MiscVt {
    u8 pad00[0x58];
    void (*slot58)(void* self, s32 a);       // +0x58
    u8 pad5C[0x64 - 0x5C];
    void (*slot64)(void* self, s32 a, s32 b);  // +0x64
    u8 pad68[0x74 - 0x68];
    void (*slot74)(void* self, s32 a);       // +0x74 (1-arg form)
    void (*slot78)(void* self, void* a);     // +0x78
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A8B4(void* a);
void* fn_8005B9F8(void* list, void* item);
void* fn_80111DA8();
void* fn_1_1E8B78(void* a);
void fn_1_1E933C(void* obj, s32 arg);
void fn_80112E94(void* a, void* b);
Rt* fn_800F5AD0();
Rt* fn_80089F80();
Rt* fn_800924F0();
Rt* fn_8008BA80();
Rt* fn_8009ACD8();
Rt* fn_8008CC54();
Rt* fn_80098284();
Rt* fn_8008A778();
extern u32 lbl_1_bss_54DE0;
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void call74(Rt* obj, s32 a) {
    ((MiscVt*)obj->vt)->slot74(obj, a);
}

extern "C" void fn_1_1DD184(MeshObj* arg0, s32 arg1) {
    Vec4 v;
    v.w = 0.0f;
    v.z = 0.0f;
    v.y = 0.0f;
    v.x = 0.0f;
    for (int i = 0; i < arg1; i += 6) {
        void* mesh = arg0->meshC;
        v.x = 0.0f;
        v.y = 0.0f;
        ((MeshVt*)((void**)mesh)[0])->slot68(mesh, i, &v.z);
        ((MeshVt*)((void**)mesh)[0])->slot98(mesh, i, -0x100);
        ((MeshVt*)((void**)mesh)[0])->slotBC(mesh, 0, i, &v);
        v.x = 1.0f;
        v.y = 0.0f;
        ((MeshVt*)((void**)mesh)[0])->slot68(mesh, i + 1, &v.z);
        ((MeshVt*)((void**)mesh)[0])->slot98(mesh, i + 1, -0x100);
        ((MeshVt*)((void**)mesh)[0])->slotBC(mesh, 0, i + 1, &v);
        v.x = 1.0f;
        v.y = 1.0f;
        ((MeshVt*)((void**)mesh)[0])->slot68(mesh, i + 2, &v.z);
        ((MeshVt*)((void**)mesh)[0])->slot98(mesh, i + 2, -0x100);
        ((MeshVt*)((void**)mesh)[0])->slotBC(mesh, 0, i + 2, &v);
        v.x = 1.0f;
        v.y = 1.0f;
        ((MeshVt*)((void**)mesh)[0])->slot68(mesh, i + 3, &v.z);
        ((MeshVt*)((void**)mesh)[0])->slot98(mesh, i + 3, -0x100);
        ((MeshVt*)((void**)mesh)[0])->slotBC(mesh, 0, i + 3, &v);
        v.x = 0.0f;
        v.y = 1.0f;
        ((MeshVt*)((void**)mesh)[0])->slot68(mesh, i + 4, &v.z);
        ((MeshVt*)((void**)mesh)[0])->slot98(mesh, i + 4, -0x100);
        ((MeshVt*)((void**)mesh)[0])->slotBC(mesh, 0, i + 4, &v);
        v.x = 0.0f;
        v.y = 0.0f;
        ((MeshVt*)((void**)mesh)[0])->slot68(mesh, i + 5, &v.z);
        ((MeshVt*)((void**)mesh)[0])->slot98(mesh, i + 5, -0x100);
        ((MeshVt*)((void**)mesh)[0])->slotBC(mesh, 0, i + 5, &v);
    }
    fn_1_1E933C(arg0, -1);
}

struct Arg1D470 {
    u8 pad00[0x3C];
    s32 field3C;      // +0x3C
};

extern "C" void fn_1_1DD470(Rt** out0, Arg1D470* arg1, void* unused, Rt** out2) {
    (void)unused;
    fn_8005A8B4(arg1);
    Rt* sp10 = (Rt*)fn_80111DA8();
    s32 sp8 = 0;
    Rt* spC = 0;
    s32 n6 = arg1->field3C * 6;
    void* r29 = fn_8005A8B4(arg1);
    releaseRef(spC);
    Rt* obj = (Rt*)fn_1_1E8B78(r29);
    spC = obj;
    sp8 = sp8 | 1;
    s32 t0 = sp8 & ~2;
    s32 t9 = t0 | 4;
    sp8 = t0;
    s32 t8 = t9 & (s32)0xFFF0FFFF;
    sp8 = t9;
    sp8 = t8;
    sp8 = t8 | 0x10000;
    ((FlagsVt*)obj->vt)->slot74(obj, &sp8, n6, 2, 0, t8, t9);
    ((FlagsVt*)obj->vt)->slot90(obj, 3, 0, 0);
    fn_8005B9F8(*(void**)((char*)sp10 + 0x20), spC);
    fn_1_1DD184((MeshObj*)spC, n6);
    *out2 = spC;
    *out0 = sp10;
    keepRef(*out0);
    releaseRef(spC);
    releaseRef(sp10);
}

extern "C" void fn_1_1DD610(Rt** out0, void* arg1, Src610* src) {
    Rt* sp24 = fn_800F5AD0();
    if (!(src->mask24 & 0x20) || src->value28 != 1) {
        fn_8005A8B4(arg1);
        Rt* o = fn_80089F80();
        call74(o, 1);
        fn_8005B9F8(*(void**)((char*)sp24 + 0x20), o);
        releaseRef(o);
    }
    if (!(src->mask24 & 2) || src->value28 != 0) {
        fn_8005A8B4(arg1);
        Rt* o = fn_800924F0();
        call74(o, 0);
        fn_8005B9F8(*(void**)((char*)sp24 + 0x20), o);
        releaseRef(o);
    }
    if (!(src->mask24 & 0x10) || src->value28 != 0) {
        fn_8005A8B4(arg1);
        Rt* o = fn_8008BA80();
        ((MiscVt*)o->vt)->slot78(o, 0);
        fn_8005B9F8(*(void**)((char*)sp24 + 0x20), o);
        releaseRef(o);
    }
    if (!(src->mask24 & 1) || src->value28 != 1 || lbl_1_bss_54DE0 == 0) {
        fn_8005A8B4(arg1);
        Rt* o = fn_8009ACD8();
        ((MiscVt*)o->vt)->slot58(o, 0);
        call74(o, lbl_1_bss_54DE0 != 0);
        fn_8005B9F8(*(void**)((char*)sp24 + 0x20), o);
        releaseRef(o);
    }
    if (!(src->mask24 & 4) || src->value28 != 0) {
        fn_8005A8B4(arg1);
        Rt* o = fn_8008CC54();
        call74(o, 0);
        fn_8005B9F8(*(void**)((char*)sp24 + 0x20), o);
        releaseRef(o);
    }
    fn_8005A8B4(arg1);
    Rt* spC = fn_80098284();
    ((MiscVt*)spC->vt)->slot58(spC, 0);
    ((MiscVt*)spC->vt)->slot78(spC, (void*)lbl_1_bss_54DE0);
    fn_8005B9F8(*(void**)((char*)sp24 + 0x20), spC);
    fn_8005A8B4(arg1);
    Rt* sp8 = fn_8008A778();
    call74(sp8, 1);
    fn_8005B9F8(*(void**)((char*)sp24 + 0x20), sp8);
    ((MiscVt*)sp24->vt)->slot64(sp24, 0x40, 1);
    *out0 = sp24;
    keepRef(*out0);
    releaseRef(sp8);
    releaseRef(spC);
    releaseRef(sp24);
}

extern "C" s32 fn_1_1DDA18(void* arg0, Src610* arg1) {
    Rt* sp18 = 0;
    Rt* sp14 = 0;
    Rt* sp10 = 0;
    Rt* spC = 0;
    fn_1_1DD610(&spC, arg0, arg1);
    keepRef(spC);
    releaseRef(sp18);
    sp18 = spC;
    releaseRef(spC);
    Rt* sp8 = 0;
    fn_1_1DD470(&sp8, (Arg1D470*)arg0, arg1, (Rt**)((char*)arg0 + 0x54));
    keepRef(sp8);
    releaseRef(sp14);
    sp14 = sp8;
    releaseRef(sp8);
    fn_80112E94(sp18, sp14);
    fn_80112E94(arg0, sp18);
    releaseRef(sp10);
    releaseRef(sp14);
    releaseRef(sp18);
    return 1;
}
