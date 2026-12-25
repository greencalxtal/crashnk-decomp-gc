// Engine unit .text 0x800699AC..0x80069C40: interned-string accessors
// (4 functions). fn_800699AC interns the string held at self+0x20;
// fn_80069A78 and fn_80069AF0 (identical code) build a string from self and
// install it in an array slot; fn_80069B68 builds two strings and compares
// them. Reconstructed from the retail disassembly; every call's arguments
// were traced in the asm.
#include "ig/ig_types.h"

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
void* fn_80046988(igU32 size);
void* fn_8004679C(void* mem);
void* fn_800468DC(void* table, void* key);
void fn_8006BD54(void* p, void* chunk);
void fn_800694A4(Holder* self, igU32 off, void** src);
void fn_8004612C(void** out, void* a, void* elem);
int strcmp(const char* a, const char* b);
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

static inline void* intern(void* s) {
    if (s == 0)
        return 0;
    ensureTable();
    return fn_800468DC(lbl_802333A8, s);
}

extern "C" void fn_800699AC(Holder* self, igU32 off) {
    void* s = **(void***)((char*)self + 0x20);
    void* interned = intern(s);  // a null string is still stored
    fn_800694A4(self, off, &interned);
    if (interned != 0)
        releaseStr(interned);
}

extern "C" void fn_80069A78(Holder* self, igU32 off, void* elem) {
    void* s;
    fn_8004612C(&s, self, elem);
    fn_800694A4(self, off, &s);
    if (s != 0)
        releaseStr(s);
}

extern "C" void fn_80069AF0(Holder* self, igU32 off, void* elem) {
    void* s;
    fn_8004612C(&s, self, elem);
    fn_800694A4(self, off, &s);
    if (s != 0)
        releaseStr(s);
}

extern "C" int fn_80069B68(Holder* self, void* a, void* b) {
    void* ref1;
    void* ref2;
    fn_8004612C(&ref1, self, a);
    void* s1 = ref1;
    if (s1 != 0)
        releaseStr(s1);
    fn_8004612C(&ref2, self, b);
    void* s2 = ref2;
    if (s2 != 0)
        releaseStr(s2);
    if (s1 == 0)
        return s2 == 0 ? 0 : -1;
    if (s2 == 0)
        return 1;
    return strcmp((const char*)s1, (const char*)s2);
}
