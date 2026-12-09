// Engine unit .text 0x8005CA48..0x8005CABC: applies a visitor to every
// element of a container read at a meta-field offset (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_8005C66C(void* self, void* arg, igS32 index, void* element);
}

extern "C" void fn_8005CA48(void* self, void* arg, void* data) {
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++)
        fn_8005C66C(self, arg, i, *(void**)((char*)data + *(igS32*)((char*)self + 8) + i * 4));
}
