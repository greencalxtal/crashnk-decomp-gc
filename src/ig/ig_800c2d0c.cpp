// ig unit .text 0x800C2D0C-0x800C2E80
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8023A720;
extern char lbl_8020AFB0[];
void* fn_80054328(void* a, void* b, void* c, int n);
extern char lbl_801F1628[];
extern char lbl_80211E44[];
extern char lbl_802085AC[];
void __ct__8igObjectFv(void* self);
void fn_800A66FC(void* p);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_800C3298(void);
void fn_8008FFA8(void);
void* fn_800C2E80(void* self, igS32 flags);
}

extern "C" void* fn_800C2D0C() {
    char* tbl = lbl_8020AFB0;
    if (!lbl_8023A720)
        lbl_8023A720 = fn_80054328(tbl + 0x3C, tbl + 0x24, tbl + 0x30, 3);
    return lbl_8023A720;
}

struct Temp800C2D68 {
    void* vt;
    igU32 refCount;
    void* _08;
    igU32 _0C;
    void* _10;
    igU32 _14;
    void* _18[8];
};

/* Creates a temporary instance, reads the context field at +0x390 from it and
 * destroys it again (fn_800C2E80 is the class destructor). */
extern "C" void* fn_800C2D68() {
    char* o = (char*)igObject::operator new(0x6B0, (igMemoryPool*)0);
    if (o) {
        Temp800C2D68* t = (Temp800C2D68*)o;
        __ct__8igObjectFv(o);
        t->vt = lbl_801F1628;
        t->_08 = 0;
        t->_10 = 0;
        t->vt = lbl_80211E44;
        t->_18[0] = 0;
        t->_18[1] = 0;
        t->_18[2] = 0;
        t->_18[3] = 0;
        t->_18[4] = 0;
        t->_18[5] = 0;
        t->_18[6] = 0;
        t->_18[7] = 0;
        fn_800A66FC(o + 0x64);
        fn_800A66FC(o + 0xA4);
        fn_80007024(o + 0xE8, (void*)fn_800C3298, (void*)fn_8008FFA8, 4, 0x10);
        *(void**)(o + 0x128) = 0;
        *(void**)(o + 0x12C) = 0;
        t->vt = lbl_802085AC;
        fn_800A66FC(o + 0x274);
        *(void**)(o + 0x42C) = 0;
        *(void**)(o + 0x430) = 0;
        *(void**)(o + 0x434) = 0;
        *(void**)(o + 0x450) = 0;
        *(void**)(o + 0x454) = 0;
    }
    void* result = *(void**)(o + lbl_802329D0->_390);
    fn_800C2E80(o, 1);
    return result;
}
