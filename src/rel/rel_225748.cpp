// REL unit .text 0x225748..0x225848: clear +0x88; when arg1 and the
// byte at +0x80 are set, store vtable slot +0xA8(arg0, *(arg0+0x8C))
// there; set +0x3C=1, call fn_1_1F8484, register the +0x84 list items
// (stride 0xC) into the +0x90 object, then move that holder into
// +0xC (addref new, release old).

#include "ig/ig_vtable_header.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
void fn_1_1F8484(void* arg0, u8 arg1);
void fn_800A2254(void* obj, void* list);
void fn_800A21B8(void* obj, void* item);
void fn_800590E4(void* p);
}

struct V {
    IG_MWCC_VT_HEADER();
    virtual void d00(); virtual void d01(); virtual void d02(); virtual void d03(); virtual void d04(); virtual void d05(); virtual void d06(); virtual void d07();
    virtual void d08(); virtual void d09(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual u32 get(void* a);  // slot 0xA8
};

extern "C" void fn_1_225748(void* arg0, u8 arg1) {
    char* p = (char*)arg0;
    RefObj* temp;
    *(u32*)(p + 0x88) = 0;
    if (arg1 != 0 && *(u8*)(p + 0x80) != 0) {
        *(u32*)(p + 0x88) = ((V*)arg0)->get(*(void**)(p + 0x8C));
    }
    *(u32*)(p + 0x3C) = 1;
    fn_1_1F8484(arg0, arg1);
    void* list = *(void**)(p + 0x84);
    s32 count = *(s32*)((char*)list + 8);
    fn_800A2254(*(void**)(p + 0x90), list);
    for (s32 i = 0; i < count; i++) {
        fn_800A21B8(*(void**)(p + 0x90), *(char**)((char*)*(void**)(p + 0x84) + 0x10) + i * 0xC);
    }
    temp = *(RefObj**)(p + 0x90);
    if (temp != 0) {
        temp->refs++;
    }
    RefObj* old = *(RefObj**)(p + 0xC);
    if (old != 0) {
        old->refs--;
        if ((old->refs & 0x7FFFFF) == 0) fn_800590E4(old);
    }
    *(void**)(p + 0xC) = temp;
}
