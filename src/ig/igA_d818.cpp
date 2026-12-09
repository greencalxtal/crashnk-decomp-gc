// Engine unit .text 0x8005D818..0x8005D92C: reconciles one element pair of
// two object arrays, notifying the donor through its vtable (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_80059F58(void* x, void* y);
void* fn_8005A4DC(void* obj, igS32 flag);
void fn_8005D484(void* self, void* data, igObject* value);
}

class igVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void vf14(); // +0x40
};

extern "C" void fn_8005D818(void* self, void* a, void* b) {
    igS32 offset = *(igS32*)((char*)self + 8);
    igObject* x = *(igObject**)((char*)a + offset);
    igObject* y = *(igObject**)((char*)b + offset);
    if (!x && !y)
        return;
    if (x && y) {
        ((igVt*)y)->vf14();
        fn_80059F58(x, y);
        return;
    }
    if (!x) {
        ((igVt*)y)->vf14();
        igObject* r = (igObject*)fn_8005A4DC(y, 1);
        fn_8005D484(self, a, r);
        if (!*(igU8*)((char*)self + 0x35) && r)
            r->release();
        return;
    }
    if (!y)
        fn_8005D484(self, a, 0);
}
