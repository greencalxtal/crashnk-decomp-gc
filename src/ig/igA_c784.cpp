// Engine unit .text 0x8005C784..0x8005C838: fills a container's element
// slots with the values held by another object's list (1 function).
#include "ig/ig_object.h"

extern "C" {
void* fn_8005A8B4(void* self);
void* fn_800561D8(void* list, void* element);
void fn_8005C66C(void* self, void* data, igS32 index, igObject* value);
}

extern "C" void fn_8005C784(void* self, void* data) {
    if (!*(igU8*)((char*)self + 0x34))
        return;
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++) {
        igObject* value = (igObject*)fn_800561D8(*(void**)((char*)self + 0x38),
                                                 fn_8005A8B4(data));
        fn_8005C66C(self, data, i, value);
        if (*(igU8*)((char*)self + 0x3C))
            value->release();
    }
}
