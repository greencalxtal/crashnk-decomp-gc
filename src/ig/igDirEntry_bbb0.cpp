// Engine unit .text 0x8005BBB0..0x8005BC74: removes a run of object references.
#include "ig/ig_object.h"

extern "C" void fn_80028808(void*, igS32, igS32);

extern "C" void fn_8005BBB0(void* self, igS32 start, igS32 n) {
    for (igS32 i = start; i < start + n; i++) {
        igObject* object = (*(igObject***)((char*)self + 0x10))[i];
        if (object)
            object->release();
    }
    fn_80028808(self, start, n);
    igS32 count = *(igS32*)((char*)self + 8);
    igS32 end = count + n;
    for (igS32 j = count; j < end; j++)
        (*(igObject***)((char*)self + 0x10))[j] = 0;
}
