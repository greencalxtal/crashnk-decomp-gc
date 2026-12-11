// Engine unit .text 0x8005D7C8..0x8005D818: array element setters.
#include "ig/ig_object.h"

extern "C" void fn_8005D484(void*, igS32, void*);

extern "C" void fn_8005D7C8(void* self, igS32 index) {
    fn_8005D484(self, index, *(igObject**)(*(char**)((char*)self + 0x20)));
}

// index (r4) is passed through; the value is the element at byte offset
// `offset` (r5) of the array data.
extern "C" void fn_8005D7F0(void* self, igS32 index, igS32 offset) {
    fn_8005D484(self, index,
                *(igObject**)((char*)offset + *(igS32*)((char*)self + 8)));
}
