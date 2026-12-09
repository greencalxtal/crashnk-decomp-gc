// Engine unit .text 0x8005C9DC..0x8005CA48: applies a visitor to every
// element of a container (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_8005C66C(void* self, void* arg, igS32 index, void* element);
}

extern "C" void fn_8005C9DC(void* self, void* arg) {
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++)
        fn_8005C66C(self, arg, i, (*(void***)((char*)self + 0x20))[i]);
}
