// Engine unit .text 0x800EBBF0..0x800EBF94: one function, fn_800EBBF0.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Names are local placeholders: only offsets, call
// targets and constants are verified from retail.
//
// Two flag bytes gate the work. +0xFC copies two matrices (from an element
// fetched through the +0x34/+0x44 tables of arg1, and from arg1+0xA4) into
// self, derives the +0x79 mode byte, runs a matrix multiply at self plus the
// offset stored in lbl_8023E1E4, then either bails out (mode 0 and the
// component's vtable+0x58 returns non-zero) or calls vtable+0x50 on the
// component's +0xC sub-object (after vtable+0x5C(1) in the mode-0 path).
// +0xFD pushes three values onto arg1's vectors at +0xF8/+0xFC/+0x100, calls
// fn_800F5094 when +0x2C is set, truncates each vector back by one and
// returns that call's result (0 when +0x2C is clear or +0xFD is clear).
// When the +0x79 mode byte is set the cached +0x24/+0x28 values are used,
// otherwise they are re-fetched through the component's vtable+0x60/+0x68
// at each use, exactly as retail re-evaluates them.

#include "ig/ig_types.h"

extern "C" {
void fn_800282F4(void* vec, igS32 count, igS32 size);
void fn_800288A4(void* vec, igS32 index);
void fn_800A67F4(void* out, void* a, void* b);
void fn_800A6E3C(void* dst, void* src);
void* fn_800F5094(void* arg0, void* arg1);
}

struct Vec {
    igU8 pad00[0x8];
    igS32 count;   // 0x8
    igS32 cap;     // 0xC
    void** data;   // 0x10
};

struct IndexGlobal {
    igU8 pad00[0x8];
    igS32 index;   // 0x8
};

struct OffsetGlobal {
    igU8 pad00[0x8];
    igS32 offset;   // 0x8
};

extern "C" {
extern IndexGlobal* lbl_80239590;
extern OffsetGlobal* lbl_8023E1E4;
}

struct Elem {
    igU8 pad00[0x8];
    igU32 count;    // 0x8
    igU8 pad0C[0x4];
    void** items;   // 0x10
};

struct Level1 {
    igU8 pad00[0x10];
    void** items;   // 0x10
};

struct Level2 {
    igU8 pad00[0x10];
    Level1* f10;      // 0x10
    igU8 pad14[0x30];
    igS32* f44;       // 0x44
};

struct CountObj {
    igU8 pad00[0x8];
    igS32 f8;   // 0x8
};

struct Comp {
    igU8 pad00[0xC];
    void* fC;   // 0xC, sub-object with its own vtable
};

struct Self {
    igU8 pad00[0x20];
    Comp* comp;        // 0x20
    void* cached24;    // 0x24
    void* cached28;    // 0x28
    void* f2C;         // 0x2C
    igU8 pad30[0x4];
    CountObj* f34;     // 0x34
    igU8 pad38[0x40];
    igU8 f78;          // 0x78
    igU8 f79;          // 0x79
    igU8 pad7A[0x2];
    igU8 matrix7C[0x40];   // 0x7C
    igU8 matrixBC[0x40];   // 0xBC
    igU8 flagFC;           // 0xFC
    igU8 flagFD;           // 0xFD
};

struct Arg1 {
    igU8 pad00[0x34];
    Level2* f34;            // 0x34
    igU8 pad38[0x6C];
    igU8 srcA4[0x40];       // 0xA4
    igU8 padE4[0x14];
    Vec* vecF8;             // 0xF8
    Vec* vecFC;             // 0xFC
    Vec* vec100;            // 0x100
};

typedef void* (*RetFn)(void* self);
typedef igU32 (*RetU32Fn)(void* self);
typedef void (*ArgFn)(void* self, igS32 arg);
typedef void* (*TwoArgRetFn)(void* self, void* arg1, void* arg2);
typedef void (*Sub50Fn)(void* self, void* arg1, void* arg2, void* a, void* b, void* c, void* d);

static inline void* vtCall0(void* obj, int off) {
    void** vt = *(void***)obj;
    return ((RetFn)vt[off / 4])(obj);
}

static inline igU32 vtCall0u(void* obj, int off) {
    void** vt = *(void***)obj;
    return ((RetU32Fn)vt[off / 4])(obj);
}

static inline void vtCall1(void* obj, int off, igS32 arg) {
    void** vt = *(void***)obj;
    ((ArgFn)vt[off / 4])(obj, arg);
}

static inline void* vtCall2(void* obj, int off, void* arg1, void* arg2) {
    void** vt = *(void***)obj;
    return ((TwoArgRetFn)vt[off / 4])(obj, arg1, arg2);
}

static inline void vtCallSub50(void* obj, void* arg1, void* arg2, void* a, void* b, void* c, void* d) {
    void** vt = *(void***)obj;
    ((Sub50Fn)vt[0x50 / 4])(obj, arg1, arg2, a, b, c, d);
}

static inline void vecPush(Vec* vec, void* value) {
    igS32 n = vec->count;
    if (n < vec->cap) {
        vec->count = n + 1;
    } else {
        fn_800282F4(vec, n + 1, 4);
    }
    vec->data[n] = value;
}

extern "C" void* fn_800EBBF0(Self* self, Arg1* arg1) {
    if (self->flagFC != 0) {
        Level2* lvl = arg1->f34;
        Elem* elem = (Elem*)lvl->f10->items[lvl->f44[lbl_80239590->index]];
        void* sub = elem->count > 0 ? elem->items[elem->count - 1] : (void*)0;
        // Retail adds 0xC unconditionally: a null sub passes 0xC as src.
        fn_800A6E3C(self->matrix7C, (void*)((char*)sub + 0xC));
        fn_800A6E3C(self->matrixBC, arg1->srcA4);
        if (self->f34->f8 == 0 && self->f78 == 0) {
            self->f79 = 0;
        } else {
            self->f79 = 1;
        }
        void* dest = (void*)((char*)self + lbl_8023E1E4->offset);
        void* a = self->f79 != 0 ? self->cached24 : vtCall0(self->comp, 0x60);
        fn_800A67F4(a, dest, self->matrix7C);
        void* res54 = vtCall2(self->comp, 0x54, arg1, self);
        if (self->f79 == 0) {
            if ((igU8)vtCall0u(self->comp, 0x58) != 0) {
                goto flagFD;
            }
            vtCall1(self->comp, 0x5C, 1);
        }
        {
            void* subObj = self->comp->fC;
            CountObj* owner = self->f34;
            void* a2 = self->f79 != 0 ? self->cached24 : vtCall0(self->comp, 0x60);
            void* b2 = self->f79 != 0 ? self->cached28 : vtCall0(self->comp, 0x68);
            vtCallSub50(subObj, arg1, self, res54, a2, b2, owner);
        }
    }
flagFD:
    if (self->flagFD != 0) {
        void* result;
        void* a = self->f79 != 0 ? self->cached24 : vtCall0(self->comp, 0x60);
        vecPush(arg1->vecF8, a);
        void* c = (void*)vtCall0u(self->comp->fC, 0x58);
        void* b = self->f79 != 0 ? self->cached28 : vtCall0(self->comp, 0x68);
        vecPush(arg1->vecFC, b);
        vecPush(arg1->vec100, c);
        if (self->f2C != 0) {
            result = fn_800F5094(self->f2C, arg1);
        } else {
            result = 0;
        }
        fn_800288A4(arg1->vecF8, arg1->vecF8->count - 1);
        fn_800288A4(arg1->vecFC, arg1->vecFC->count - 1);
        fn_800288A4(arg1->vec100, arg1->vec100->count - 1);
        return result;
    }
    return 0;
}
