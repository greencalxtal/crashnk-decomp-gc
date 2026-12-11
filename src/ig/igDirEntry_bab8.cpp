// Engine unit .text 0x8005BAB8..0x8005BBB0: resizes an object array.
#include "ig/ig_object.h"

extern "C" void* memset(void*, igS32, igU32);
extern "C" void fn_800282F4(void* self, igS32 count, igS32 size);

extern "C" void fn_8005BAB8(void* self, igS32 newCount) {
    igS32 i = newCount;
    igS32 count = *(igS32*)((char*)self + 8);
    if (newCount <= count) {
        for (; i < count; i++) {
            igObject* object = (*(igObject***)((char*)self + 0x10))[i];
            if (object)
                object->release();
        }
        for (i = newCount; i < count; i++)
            (*(igObject***)((char*)self + 0x10))[i] = 0;
        *(igS32*)((char*)self + 8) = newCount;
        return;
    }
    if (newCount >= 0) {
        if (newCount <= *(igS32*)((char*)self + 0xC))
            *(igS32*)((char*)self + 8) = newCount;
        else
            fn_800282F4(self, newCount, 4);
    }
    memset(*(char**)((char*)self + 0x10) + count * 4, 0, (newCount - count) * 4);
}
