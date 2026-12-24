// ig unit .text 0x80134758-0x801349BC

#include "ig/ig_twins.h"

extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, int count);
extern "C" char* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void* fn_800575B0(void* pool);
extern "C" void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 index);

struct Names {
    char s[0x200]; // string table of the class; keeps its base in a register
};

// lazily looked up meta object cached in a static slot
static inline void* cached(void*& slot) {
    if (slot == 0)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

extern "C" igMetaObject* lbl_80242298;
extern "C" char lbl_8021D760[];
extern "C" void* lbl_80239990;
extern "C" void* lbl_802399D8;
extern "C" void* lbl_80232AC0;
extern "C" const double lbl_801E7F08;
extern "C" const float lbl_801E7F10;
extern "C" void fn_8002C934(void* field, double value);
extern "C" void fn_80031D30(void* field, const char* name);
extern "C" void fn_8001CBF4();
extern "C" void fn_80045A94(void* field, igS32 value);
extern "C" void fn_800ADC60(void* field, const float* v);
extern "C" void fn_80134290();

extern "C" void fn_80134758() {
    igMetaObject* meta = lbl_80242298;
    Names* base = (Names*)lbl_8021D760;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base->s + 0x24, 9);
    char* f = fn_80056674(meta, n);
    *(void**)(f + 0x38) = cached(lbl_80239990);
    f[0x34] = 1;
    f = fn_80056674(meta, n + 1);
    *(void**)(f + 0x38) = cached(lbl_802399D8);
    f[0x34] = 1;
    f = fn_80056674(meta, n + 2);
    *(void**)(f + 0x38) = cached(lbl_80239990);
    f[0x34] = 1;
    f = fn_80056674(meta, n + 3);
    *(void**)(f + 0x38) = cached(lbl_80232AC0);
    f[0x34] = 1;
    fn_8002C934(fn_80056674(meta, n + 4), lbl_801E7F08);
    f = fn_80056674(meta, n + 6);
    fn_80031D30(f, base->s + 0x130);
    *(void (**)())(f + 0x34) = fn_8001CBF4;
    f = fn_80056674(meta, n + 7);
    fn_80045A94(f, 1);
    f[0x26] = 0;
    void* field = fn_80056674(meta, n + 8);
    float v[3];
    v[2] = v[1] = v[0] = lbl_801E7F10;
    fn_800ADC60(field, v);
    fn_80056738(meta, base->s + 0xC4, base->s + 0xE8, base->s + 0x10C, n);
    *(void (**)())((char*)lbl_80242298 + 0x3C) = fn_80134290;
}
