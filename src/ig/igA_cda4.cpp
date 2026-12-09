// Engine unit .text 0x8005CDA4..0x8005CE20: visits every element of a
// container through its meta field offset (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_8005A394(void* object, void* c, void* d);
}

extern "C" void fn_8005CDA4(void* self, void* data, void* c, void* d) {
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++) {
        void* obj = *(void**)((char*)data + *(igS32*)((char*)self + 8) + i * 4);
        if (obj)
            fn_8005A394(obj, c, d);
    }
}
