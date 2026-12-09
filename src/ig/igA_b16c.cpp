// Engine unit .text 0x8005B16C..0x8005B1E8: forwards the stored owner flag and
// lets the stored object run its +0x3C slot (2 functions).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
void fn_80058BDC(void* self, void* a);
}

extern "C" void fn_8005B16C(void* self, igU8 flag) {
    void* p = *(void**)((char*)self + 0x18);
    if (p) {
        if (flag)
            fn_80058BDC(p, *(void**)((char*)self + 0x1C));
        else
            fn_80058BDC(p, 0);
    }
}

extern "C" void fn_8005B1B8(void* self) {
    ((igObjectVt0*)*(void**)((char*)self + 0x18))->v0x03C();
}
