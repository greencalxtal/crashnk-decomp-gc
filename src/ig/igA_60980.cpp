// Engine unit .text 0x80060980..0x800609C8: hashed field lookup (1 function).
#include "ig/ig_object.h"

extern "C" void* fn_8002B77C(void* key, void* elem, igS32 a, igS32 b);

extern "C" void* fn_80060980(void* self, void* data, void* key) {
    if (*(igU8*)((char*)self + 0x26) == 1) {
        void* elem = *(void**)((char*)data + *(igS32*)((char*)self + 8));
        return fn_8002B77C(key, elem, 0, 0);
    }
    return (void*)-1;
}
