// Engine unit .text 0x8006FA80..0x8006FDB8: a locked object list and its
// singleton (6 functions). fn_8006FA80 refreshes a cached handle;
// fn_8006FACC pushes a refcounted object onto the list under a lock;
// fn_8006FB78 removes one; fn_8006FC2C enters the lock; fn_8006FC64 creates
// the singleton and fn_8006FCFC releases it. Reconstructed from the retail
// disassembly; every call's arguments were traced in the asm.
#include "ig/ig_types.h"

extern "C" {
extern void* lbl_80233C80;

void fn_8004E1C0();
void* fn_8006FDC8();
void* fn_80070574();
void fn_800590E4(void* obj);
void fn_800282F4(void* vec, igU32 count, igU32 size);
void fn_800288A4(void* vec, igU32 index);
void* fn_8005A688(void* self, igU32 arg, igU32 count);
}

typedef void (*LockFn)(void* out, void* self);
typedef void (*CallFn)(void* self);
typedef void* (*RetFn)(void* self);
typedef void (*ArgFn)(void* self, void* arg);

struct RefObj {
    void* vt;  // 0
    int ref;   // 4
};

struct Vec {
    int unk0;     // 0
    int unk4;     // 4
    int count;    // 8
    int cap;      // 0xC
    void** data;  // 0x10
};

struct Holder {
    void* vt;          // 0
    igU32 _4;          // 4
    Vec* vec;          // 8
    void* lock;        // 0xC
    igU8 _10[0x10];    // 0x10
    void* h20;         // 0x20
    igU32 unk24;       // 0x24
};

static void* vtCall(void* obj, int off) {
    void** vt = *(void***)obj;
    return ((RetFn)vt[off / 4])(obj);
}

static void vtArg(void* obj, int off, void* arg) {
    void** vt = *(void***)obj;
    ((ArgFn)vt[off / 4])(obj, arg);
}

static void lockCall(void* lock, int off) {
    igU32 res[2];
    void** vt = *(void***)lock;
    ((LockFn)vt[off / 4])(res, lock);
}

extern "C" void fn_8006FA80(Holder* self) {
    igU16 count = (igU16)(igU32)vtCall(self, 0x9C);
    self->h20 = fn_8005A688(self, self->unk24, count);
}

extern "C" void fn_8006FACC(Holder* self, RefObj* obj) {
    obj->ref++;
    lockCall(self->lock, 0x80);
    Vec* v = self->vec;
    int n = v->count;
    if (n < v->cap)
        v->count = n + 1;
    else
        fn_800282F4(v, n + 1, 4);
    v->data[n] = obj;
    lockCall(self->lock, 0x70);
}

extern "C" void fn_8006FB78(Holder* self, void* obj) {
    lockCall(self->lock, 0x80);
    Vec* v = self->vec;
    int idx = -1;
    for (int i = 0; i < v->count; i++) {
        if (v->data[i] == obj) {
            idx = i;
            break;
        }
    }
    if (idx >= 0)
        fn_800288A4(v, idx);
    lockCall(self->lock, 0x70);
}

extern "C" void fn_8006FC2C(Holder* self) {
    igU32 res[2];
    void** vt = *(void***)self->lock;
    ((LockFn)vt[0x50 / 4])(res, self->lock);
}

extern "C" void fn_8006FC64() {
    fn_8004E1C0();
    lbl_80233C80 = fn_8006FDC8();
    fn_8004E1C0();
    RefObj* obj = (RefObj*)fn_80070574();
    ((char*)obj)[0x2C] = 1;
    vtCall(obj, 0xD0);
    vtArg(lbl_80233C80, 0x54, obj);
    if ((--obj->ref & 0x7FFFFF) == 0)
        fn_800590E4(obj);
}

extern "C" void fn_8006FCFC() {
    RefObj* obj = (RefObj*)vtCall(lbl_80233C80, 0x50);
    vtArg(lbl_80233C80, 0x58, obj);
    if ((--obj->ref & 0x7FFFFF) == 0)
        fn_800590E4(obj);
    if ((--((RefObj*)lbl_80233C80)->ref & 0x7FFFFF) == 0)
        fn_800590E4(lbl_80233C80);
    lbl_80233C80 = 0;
}
