// ig unit .text 0x800FB190-0x800FB718
// fn_800FB190: true when the object at +0x20 has its flag set and its +0xA0 handle
// (refreshed from fn_8009768C) reports state 1. fn_800FB27C copies up to 8 flags of
// the other object's list at +0x90 into the flag byte. fn_800FB310 rebuilds the two
// reference lists (+0x28, +0x2C) from the lbl_802408A8 meta table. fn_800FB504 builds
// the handle chain at +0xAC once.

#include "ig/ig_twins.h"

extern "C" {
extern void* lbl_802408A8;
extern void* lbl_8023F720;
extern void* lbl_8023F1E8;
void fn_800FABAC(void);
igS32 fn_800F7650(igS32 a, igS32 b);
void* fn_8009768C(void* self, igS32 index);
void* fn_8005A8B4(void* self);
void fn_80097578(void* self, void* value, igS32 index);
void* fn_80097A64(void* pool);
void* fn_80098284(void* pool);
void* fn_800CC6E4(void* pool);
igS32 fn_80056A68(void* self);
void* fn_800569BC(void* self, igS32 target);
void* fn_801361E0(void* t, void* value, void* fn);
igS32 fn_801362B8(void* a, void* b);
void fn_800FB148(void* self, igS32 idx, igS32 flag); // uses the low byte
igU8 fn_800FB188(void* self);
}

// Drops one reference of a counted object (count at +4, low 23 bits).
static void releaseRef(void* p) {
    if (p) {
        igU32* count = (igU32*)((igU8*)p + 4);
        *count -= 1;
        if ((*count & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

// Adds one reference (the +4 word).
static void addRef(void* p) {
    if (p)
        *(igU32*)((igU8*)p + 4) += 1;
}

// Releases every entry of a counted pointer list (count at +8, items at +0x10), then empties it.
static void clearList(igU8* list) {
    igS32 n = *(igS32*)(list + 8);
    for (igS32 i = 0; i < n; i++)
        releaseRef(((void**)*(void**)(list + 0x10))[i]);
    n = *(igS32*)(list + 8);
    for (igS32 i = 0; i < n; i++)
        ((void**)*(void**)(list + 0x10))[i] = 0;
    *(igU32*)(list + 8) = 0;
}

extern "C" igS32 fn_800FB190(void* self) {
    igU8* s = (igU8*)self;
    if (*(void**)(s + 0x20) == 0 || fn_800FB188(self) == 0 || *(igU32*)(*(igU8**)(s + 0x38) + 8) == 0)
        return 0;
    if (*(void**)(s + 0xA0) == 0) {
        void* temp = fn_8009768C(*(void**)(*(igU8**)(s + 0x20) + 0xC), 0);
        addRef(temp);
        releaseRef(*(void**)(s + 0xA0));
        *(void**)(s + 0xA0) = temp;
        if (temp == 0)
            return 0;
    }
    return *(igS32*)(*(igU8**)(s + 0xA0) + 0x10) == 1;
}

extern "C" void fn_800FB27C(void* self, void* other) {
    igU8* s = (igU8*)self;
    igU32 key = *(igU32*)((igU8*)other + 0x34);
    igU8* list = *(igU8**)(s + 0x90);
    igS32 n = 0;
    if (list)
        n = *(igS32*)(list + 8);
    if (n > 8)
        n = 8;
    for (igS32 i = 0; i < n; i++)
        fn_800FB148(self, i, fn_800F7650(key, ((igS32*)*(void**)(list + 0x10))[i]));
}

extern "C" void fn_800FB310(void* self, void* other) {
    igU8* s = (igU8*)self;
    void* meta = lbl_802408A8;
    void* ctx = lbl_8023F720;
    igS32 count = fn_80056A68(meta);
    void* tmp[32];
    for (igS32 i = 0; i < count; i++) {
        igU8* f = (igU8*)fn_800569BC(meta, i);
        igU32* table = *(igU32**)((igU8*)ctx + 0x10);
        tmp[i] = (void*)table[*(igU32*)(f + 8)];
        fn_801361E0(ctx, f, (void*)fn_800FABAC);
    }
    lbl_8023F1E8 = self;
    clearList(*(igU8**)(s + 0x28));
    clearList(*(igU8**)(s + 0x2C));
    fn_801362B8(other, self);
    for (igS32 i = 0; i < count; i++)
        fn_801361E0(ctx, fn_800569BC(meta, i), tmp[i]);
}

extern "C" void fn_800FB504(void* self) {
    igU8* s = (igU8*)self;
    if (*(void**)(s + 0xAC) != 0)
        return;
    void* a = fn_8005A8B4(self);
    igU8* sp10 = (igU8*)fn_800CC6E4(a);
    void** vt = *(void***)sp10;
    ((void (*)(void*, igU32))vt[0x64 / 4])(sp10, 1);
    vt = *(void***)sp10;
    ((void (*)(void*, igU32))vt[0x68 / 4])(sp10, 1);
    vt = *(void***)sp10;
    ((void (*)(void*, igU32))vt[0x6C / 4])(sp10, 5);
    vt = *(void***)sp10;
    ((void (*)(void*))vt[0x70 / 4])(sp10);
    igU8* color = *(igU8**)(sp10 + 0x34);
    color[0] = 0xFF;
    color[1] = 0xFF;
    color[2] = 0xFF;
    igU8* spC = (igU8*)fn_80097A64(fn_8005A8B4(self));
    fn_80097578(spC, sp10, 0);
    vt = *(void***)spC;
    ((void (*)(void*, igU32))vt[0x74 / 4])(spC, 0);
    vt = *(void***)spC;
    ((void (*)(void*, igU32))vt[0x78 / 4])(spC, 0);
    vt = *(void***)spC;
    ((void (*)(void*, igU32))vt[0x7C / 4])(spC, 0);
    vt = *(void***)spC;
    ((void (*)(void*, igU32))vt[0x80 / 4])(spC, 0);
    igU8* h = (igU8*)fn_80098284(fn_8005A8B4(self));
    vt = *(void***)h;
    ((void (*)(void*, void*))vt[0x78 / 4])(h, spC);
    addRef(h);
    releaseRef(*(void**)(s + 0xAC));
    *(void**)(s + 0xAC) = h;
    releaseRef(h);
    releaseRef(spC);
    releaseRef(sp10);
}
