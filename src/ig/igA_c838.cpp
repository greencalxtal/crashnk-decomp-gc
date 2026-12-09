// Engine unit .text 0x8005C838..0x8005C8C8: releases every element of a
// container read at a meta-field offset (1 function).
#include "ig/ig_object.h"

extern "C" void fn_8005C838(void* self, void* data) {
    if (!*(igU8*)((char*)self + 0x35))
        return;
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++) {
        igObject* obj = *(igObject**)((char*)data + *(igS32*)((char*)self + 8) + i * 4);
        if (obj)
            obj->release();
    }
}
