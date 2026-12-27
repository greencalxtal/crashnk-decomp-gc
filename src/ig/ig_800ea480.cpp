// ig unit .text 0x800EA480..0x800EAB38: fn_800EA480 (reversed vec3 copy into a
// strided array), fn_800EA4D4 (virtual begin/end pass over a sub-object
// through the global managers), fn_800EA770 and fn_800EA93C (the two
// per-flag update routines that call them). Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
void fn_800D84A4(void* desc);
void fn_800D8938(void* self);
void fn_800D8B44(void* self, void* v);
void fn_800ADDB8(void);
void fn_800AD50C(void);
void fn_8003A334(void);
void fn_800EA430(void* desc, void* src, igU32 n);
extern void* lbl_80239B54;
extern void* lbl_80239AEC;
extern void* lbl_80232FE4;
extern void* lbl_8023ADA8;
void fn_800EA4D4(void* self);
void fn_800EA480(igF32* src, void* desc);
}

// Scratch record passed to fn_800D84A4 and the begin/end virtuals of self.
struct Desc {
    igU32 f00;   // 0x00
    igU32 f04;   // 0x04 kind
    igU32 f08;   // 0x08
    igU32 count; // 0x0C
    void* data;  // 0x10
    igU32 bytes; // 0x14
    igU32 f18;   // 0x18 fn_800D84A4 clears 7 words
};

struct Self {
    void* vt;        // 0x00
    igU32 _04;
    void* s08;       // 0x08 Sub*
    igU32 count0C;   // 0x0C
    igU8 _10[8];
    void* mgr18;     // 0x18
    igU8 _1C[0x14];
    igU32 flag30;    // 0x30
};

struct Sub {
    igU8 _00[4];
    void* p04;       // 0x04
    igU8 _08[0x3C];
    void* p44;       // 0x44
    void* p48;       // 0x48
};

typedef void* (*VGet)(void*);
typedef void (*VVoid)(void*);
typedef void (*VRange)(void*, Desc*, igU32);
typedef void* (*VRealloc)(void*, void*, igU32);

static void* vslot(void* o, igU32 off) {
    return *(void**)((igU8*)*(void**)o + off);
}

extern "C" void fn_800EA480(igF32* src, void* descp) {
    Desc* d = (Desc*)descp;
    for (igU32 i = 0; i < d->count; i++) {
        igU32 k = d->count - 1 - i;
        igF32* s = (igF32*)((igU8*)src + k * 12);
        igF32* o = (igF32*)((igU8*)d->data + k * d->bytes);
        o[0] = s[0];
        o[1] = s[1];
        o[2] = s[2];
    }
}

extern "C" void fn_800EA4D4(void* self) {
#ifdef PORT
    // Converts the vertex arrays to big-endian for GX; the port's GX reads host order.
    return;
#endif
    Self* s = (Self*)self;
    Desc d;
    igU32 flags = *(igU32*)((VGet)vslot(self, 0x58))(self);
    fn_800D84A4(&d);
    d.f08 = 0;
    d.count = s->count0C;

    if (flags & 1) {
        d.f00 = 0;
        d.f04 = 0;
        ((VRange)vslot(self, 0x60))(self, &d, 0);
        igU32 n = s->count0C;
        if (lbl_80239B54 == 0) {
            fn_800ADDB8();
        }
        ((VRealloc)vslot(lbl_80239B54, 0xC4))(lbl_80239B54, d.data, n);
        ((VRange)vslot(self, 0x64))(self, &d, 0);
    }

    if (flags & 2) {
        d.f00 = 0;
        d.f04 = 1;
        ((VRange)vslot(self, 0x60))(self, &d, 0);
        igU32 elems = d.bytes / 12;
        igU32 total = elems * s->count0C;
        if (lbl_80239B54 == 0) {
            fn_800ADDB8();
        }
        ((VRealloc)vslot(lbl_80239B54, 0xC4))(lbl_80239B54, d.data, total);
        ((VRange)vslot(self, 0x64))(self, &d, 0);
    }

    // Loop over ((flags >> 16) & 0xF) entries, each through lbl_80239AEC.
    igU32 cnt = (flags >> 16) & 0xF;
    for (igU32 i = 0; i < cnt; i++) {
        d.f00 = i;
        d.f04 = 3;
        ((VRange)vslot(self, 0x60))(self, &d, 0);
        igU32 n = s->count0C;
        if (lbl_80239AEC == 0) {
            fn_800AD50C();
        }
        ((VRealloc)vslot(lbl_80239AEC, 0xC4))(lbl_80239AEC, d.data, n);
        ((VRange)vslot(self, 0x64))(self, &d, 0);
    }

    if ((flags >> 20) & 3) {
        d.f00 = 0;
        d.f04 = 6;
        ((VRange)vslot(self, 0x60))(self, &d, 0);
        igU32 n = s->count0C;
        if (lbl_80232FE4 == 0) {
            fn_8003A334();
        }
        ((VRealloc)vslot(lbl_80232FE4, 0xC4))(lbl_80232FE4, d.data, n);
        ((VRange)vslot(self, 0x64))(self, &d, 0);
    }
}

extern "C" void fn_800EA770(void* self) {
    Self* s = (Self*)self;
    fn_800EA4D4(self);
    igU32 flags = *(igU32*)((VGet)vslot(self, 0x58))(self);
    ((VVoid)vslot(self, 0xF0))(self);
    Desc d;
    fn_800D84A4(&d);
    igU32 r30 = flags & 0x400000;
    igU32 r29 = flags & 0x800000;
    Sub* sub = (Sub*)s->s08;

    if (r30) {
        d.f00 = 0;
        d.f04 = 7;
        ((VRange)vslot(self, 0x60))(self, &d, 0);
        fn_800EA430(&d, sub->p44, 12);
        ((VRange)vslot(self, 0x64))(self, &d, 1);
    }
    if (r29) {
        d.f00 = 0;
        d.f04 = 8;
        ((VRange)vslot(self, 0x60))(self, &d, 0);
        fn_800EA430(&d, sub->p48, 12);
        ((VRange)vslot(self, 0x64))(self, &d, 1);
    }
    if ((flags & 2) && (r30 || r29)) {
        d.f00 = 0;
        d.f04 = 1;
        ((VRange)vslot(self, 0x60))(self, &d, 0);
        fn_800EA430(&d, sub->p04, 12);
        ((VRange)vslot(self, 0x64))(self, &d, 1);
        igU32 bytes = s->count0C * 12;
        sub->p04 = ((VRealloc)vslot(s->mgr18, 0xC4))(s->mgr18, sub->p04, bytes);
    }
}

extern "C" void fn_800EA93C(void* self, void* v) {
    Self* s = (Self*)self;
    fn_800D8938(self);
    if (lbl_8023ADA8 == v) {
        fn_800D8B44(self, v);
    }
    igU32 flags = *(igU32*)((VGet)vslot(self, 0x58))(self);
    igU32 r28 = flags & 0x400000;
    if (r28 || (flags & 0x800000)) {
        Sub* sub = (Sub*)s->s08;
        sub->p04 = ((VRealloc)vslot(s->mgr18, 0xC4))(s->mgr18, sub->p04, s->count0C * 0x24);
        Desc d;
        fn_800D84A4(&d);
        if (flags & 2) {
            d.f00 = 0;
            d.f04 = 1;
            ((VRange)vslot(self, 0x60))(self, &d, 0);
            fn_800EA480((igF32*)sub->p04, &d);
            ((VRange)vslot(self, 0x64))(self, &d, 1);
        }
        if (r28) {
            d.f00 = 0;
            d.f04 = 7;
            ((VRange)vslot(self, 0x60))(self, &d, 0);
            fn_800EA480((igF32*)sub->p44, &d);
            ((VRange)vslot(self, 0x64))(self, &d, 1);
        }
        if (flags & 0x800000) {
            d.f00 = 0;
            d.f04 = 8;
            ((VRange)vslot(self, 0x60))(self, &d, 0);
            fn_800EA480((igF32*)sub->p48, &d);
            ((VRange)vslot(self, 0x64))(self, &d, 1);
        }
    }
    ((VVoid)vslot(self, 0xE8))(self);
    fn_800EA4D4(self);
    s->flag30 = 1;
}
