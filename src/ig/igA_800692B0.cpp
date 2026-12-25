// Engine unit .text 0x800692B0..0x80069548: interned-string table accessors
// (6 functions). fn_800692B0/fn_800692E8 are small lifecycle hooks;
// fn_8006932C interns a string into a lazily created table and stores it at
// *out, returning its length; fn_800693DC looks a string up and installs it in
// an array slot; fn_800694A4 swaps a refcounted string into the slot;
// fn_80069524 is the refcounting copy. Reconstructed from the retail
// disassembly; every call's arguments were traced in the asm.
#include "ig/ig_types.h"

struct VObj {
    void* vt;  // 0
};

struct StrObj {
    void* vt;  // 0
    int ref;   // 4
};

struct Holder {
    void* vt;   // 0
    int unk4;   // 4
    void* arr;  // 8
};

extern "C" {
extern void* lbl_802333A8;
void fn_80069550(void* self, igU32 arg);
void fn_80058A5C(void* self);
void fn_80058A58();
void* fn_80046988(igU32 size);
void* fn_8004679C(void* mem);
void* fn_800468DC(void* table, void* key);
void fn_8006BD54(void* p, void* chunk);
void fn_800694A4(Holder* self, igU32 off, void** src);
igU32 strlen(const char* s);
}

static void ensureTable() {
    if (lbl_802333A8 == 0) {
        void* mem = fn_80046988(16);
        lbl_802333A8 = mem ? fn_8004679C(mem) : 0;
    }
}

static void releaseStr(void* s) {
    StrObj* h = (StrObj*)((char*)s - 8);
    if (--h->ref == 0)
        fn_8006BD54(h->vt, h);
}

extern "C" void fn_800692B0(void* self) {
    fn_80069550(self, 0);
    fn_80058A5C(self);
}

extern "C" void fn_800692E8(void* self) {
    fn_80058A58();
    void** vt = *(void***)self;
    ((void (*)(void*, igU32))vt[0x80 / 4])(self, 0);
}

extern "C" igU32 fn_8006932C(void* unused, void** out, const char* str) {
    ensureTable();
    void* s = fn_800468DC(lbl_802333A8, (void*)str);
    if (*out != 0)
        releaseStr(*out);
    *out = s;
    return strlen(str);
}

static inline void* intern(void* s) {
    if (s == 0)
        return 0;
    ensureTable();
    return fn_800468DC(lbl_802333A8, s);
}

extern "C" void fn_800693DC(Holder* self, igU32 off, void** str) {
    void* s = *str;
    void* interned = intern(s);  // a null string is still stored
    fn_800694A4(self, off, &interned);
    if (interned != 0)
        releaseStr(interned);
}

extern "C" void fn_800694A4(Holder* self, igU32 off, void** src) {
    void* s = *src;
    if (s != 0)
        ((StrObj*)((char*)s - 8))->ref++;
    void* old = *(void**)((char*)self->arr + off);
    if (old != 0)
        releaseStr(old);
    *(void**)((char*)self->arr + off) = *src;
}

extern "C" void fn_80069524(void** dst, void* unused, void** src) {
    *dst = *src;
    if (*dst != 0)
        ((StrObj*)((char*)*dst - 8))->ref++;
}
