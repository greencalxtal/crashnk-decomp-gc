// Engine unit .text 0x800680A0..0x80068678: the engine's growable ring buffer
// class (6 functions). fn_800680A0 pushes one element through the two locked
// sub-objects, fn_80068308/fn_80068464 query it, fn_80068354 pops one,
// fn_80068494 reallocates the ring and fn_80068574 seeks to an index.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233C80;

void* fn_8005A648(void* self, void* value);
void* fn_8005A814(void* self, void* p);
void* memmove(void* dst, const void* src, igU32 n);
}

struct Sub {
    void* vt;  // 0
};

struct Ring {
    igU8 _00[0xC];
    Sub* a0C;    // 0xC
    Sub* a10;    // 0x10
    Sub* a14;    // 0x14
    igU32 cap;   // 0x18
    igU32 count; // 0x1C
    igU32 head;  // 0x20
    void* buf;   // 0x24
    igU32 max;   // 0x28
};

extern "C" void fn_80068494(Ring* self, igU32 n);

typedef void (*Fn70)(void* out, void* self);
typedef void (*Fn78)(void* out, void* self, igU32 arg);
typedef igU32 (*Fn64)(void* self);
typedef igU32 (*Fn68)(void* self);
typedef igU32 (*Fn6C)(void* self);
typedef void* (*Fn50)(void* self);
typedef void (*Fn58)(void* out, void* self, igU32 a, igU32 b);

static inline Fn70 vt70(void* o) { return (Fn70)((void**)*(void**)o)[28]; }
static inline Fn78 vt78(void* o) { return (Fn78)((void**)*(void**)o)[30]; }
static inline Fn64 vt64(void* o) { return (Fn64)((void**)*(void**)o)[25]; }
static inline Fn68 vt68(void* o) { return (Fn68)((void**)*(void**)o)[26]; }
static inline Fn6C vt6C(void* o) { return (Fn6C)((void**)*(void**)o)[27]; }
static inline Fn50 vt50(void* o) { return (Fn50)((void**)*(void**)o)[20]; }
static inline Fn58 vt58(void* o) { return (Fn58)((void**)*(void**)o)[22]; }

extern "C" void fn_800680A0(igResult* out, Ring* self, void* arg, igU8 flag) {
    void* g = lbl_80233C80;
    if (vt68(self)(self)) {
        if (vt64(self)(self) > self->max && !flag) {
            out->value = lbl_802339DC.value;
            return;
        }
    }
    void* tmp;
    while (vt68(self)(self) && vt64(self)(self) > self->max) {
        void* r = vt50(g)(g);
        vt58(r)(&tmp, r, 0, 100000000);
    }

    vt78(self->a0C)(&tmp, self->a0C, flag);
    if ((igU32)tmp != lbl_802339D8.value) {
        out->value = lbl_802339DC.value;
        return;
    }
    if (vt68(self)(self)) {
        vt78(self->a10)(&tmp, self->a10, flag);
        if ((igU32)tmp != lbl_802339D8.value) {
            out->value = lbl_802339DC.value;
            return;
        }
        if (vt68(self)(self)) {
            igU32 n = self->cap * 2;
            if (n > self->max)
                n = self->max;
            fn_80068494(self, n);
            vt70(self->a10)(&tmp, self->a10);
        }
    }
    ((void**)self->buf)[self->count] = arg;
    self->count = (self->count + 1) % self->cap;
    vt70(self->a0C)(&tmp, self->a0C);
    vt70(self->a14)(&tmp, self->a14);
    out->value = lbl_802339D8.value;
}

extern "C" igU32 fn_80068308(Ring* self) {
    return vt6C(self->a14)(self->a14) == self->cap;
}

extern "C" void fn_80068354(igResult* out, Ring* self, igU32* dst, void* arg, igU8 flag) {
    void* tmp;
    vt78(self->a14)(&tmp, self->a14, flag);
    if ((igU32)tmp != lbl_802339D8.value) {
        out->value = lbl_802339DC.value;
        return;
    }
    vt78(self->a10)(&tmp, self->a10, flag);
    if ((igU32)tmp != lbl_802339D8.value) {
        out->value = lbl_802339DC.value;
        return;
    }
    *dst = (igU32)((void**)self->buf)[self->head];
    self->head = (self->head + 1) % self->cap;
    vt70(self->a10)(&tmp, self->a10);
    out->value = lbl_802339D8.value;
}

extern "C" igU32 fn_80068464(Ring* self) {
    return vt6C(self->a14)(self->a14);
}

extern "C" void fn_80068494(Ring* self, igU32 n) {
    if (n == self->cap)
        return;
    void* nbuf = fn_8005A648(self, (void*)(n * 4));
    igU32 head = self->head;
    igU32 count = self->count;
    if (head < count) {
        memmove(nbuf, (char*)self->buf + head * 4, (count - head) * 4);
    } else {
        igU32 first = (self->cap - head) * 4;
        memmove(nbuf, (char*)self->buf + head * 4, first);
        memmove((char*)nbuf + first, self->buf, count * 4);
    }
    fn_8005A814(self, self->buf);
    self->buf = nbuf;
    self->count = vt64(self)(self);
    self->head = 0;
    self->cap = n;
}

extern "C" void fn_80068574(igResult* out, Ring* self, igU32 idx) {
    void* tmp;
    if (idx > self->max || idx < vt64(self)(self)) {
        out->value = lbl_802339DC.value;
        return;
    }
    if (!self->buf) {
        self->cap = idx;
    } else {
        vt78(self->a10)(&tmp, self->a10, 1);
        vt78(self->a0C)(&tmp, self->a0C, 1);
        fn_80068494(self, idx);
        vt70(self->a0C)(&tmp, self->a0C);
        vt70(self->a10)(&tmp, self->a10);
    }
    out->value = lbl_802339D8.value;
}
