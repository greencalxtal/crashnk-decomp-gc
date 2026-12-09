// Engine unit .text 0x8005C8C8..0x8005C970: conditionally releases every
// element of a container and hands it to the resize helper (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_80060E8C(void* self, void* data);
}

extern "C" void fn_8005C8C8(void* self, void* data) {
    if (!*(igU8*)((char*)self + 0x26))
        return;
    if (*(igU8*)((char*)self + 0x3C)) {
        for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++) {
            igObject* obj = *(igObject**)((char*)data + *(igS32*)((char*)self + 8) + i * 4);
            if (obj)
                obj->release();
        }
    }
    fn_80060E8C(self, data);
}
