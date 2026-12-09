// Engine unit .text 0x8005D92C..0x8005DA10: reconciles one element pair of
// two object arrays and writes the result back through the setter
// (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_8005A028(void* x, void* y);
void* fn_8005A4DC(void* obj, igS32 flag);
void fn_8005D484(void* self, void* data, igObject* value);
}

extern "C" void fn_8005D92C(void* self, void* a, void* b) {
    igS32 offset = *(igS32*)((char*)self + 8);
    igObject* x = *(igObject**)((char*)a + offset);
    igObject* y = *(igObject**)((char*)b + offset);
    if (!x && !y)
        return;
    if (x && y) {
        fn_8005A028(x, y);
        return;
    }
    if (!x) {
        igObject* r = (igObject*)fn_8005A4DC(y, 0);
        fn_8005D484(self, a, r);
        if (!*(igU8*)((char*)self + 0x35) && r)
            r->release();
        return;
    }
    if (!y)
        fn_8005D484(self, a, 0);
}
