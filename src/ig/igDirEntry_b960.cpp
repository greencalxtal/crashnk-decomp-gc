// Engine unit .text 0x8005B960..0x8005BAB8: directory-entry helpers.
#include "ig/ig_object.h"

extern "C" void* memset(void*, igS32, igU32);
extern "C" void fn_80028604(void* self, igObject* value);
extern "C" void fn_8002878C(void* dst, igS32 count, void** data);

extern "C" void fn_8005B960(void* self) {
    igS32 count = *(igS32*)((char*)self + 8);
    for (igS32 i = 0; i < count; i++) {
        igObject* object = (*(igObject***)((char*)self + 0x10))[i];
        if (object)
            object->release();
    }
    if (*(igS32*)((char*)self + 8) != 0)
        memset(*(void**)((char*)self + 0x10), 0, *(igS32*)((char*)self + 8) * 4);
}

extern "C" void fn_8005B9F8(void* self, igObject* value) {
    if (value)
        value->addRef();
    igS32 count = *(igS32*)((char*)self + 8);
    if (count < *(igS32*)((char*)self + 0xC)) {
        *(igS32*)((char*)self + 8) = count + 1;
        igObject** data = *(igObject***)((char*)self + 0x10);
        data[count] = value;
        return;
    }
    fn_80028604(self, value);
}

static inline void addRefAll(void* self) {
    igS32 count = *(igS32*)((char*)self + 8);
    igObject** data = *(igObject***)((char*)self + 0x10);
    for (igS32 i = 0; i < count; i++) {
        igObject* object = data[i];
        if (object)
            object->addRef();
    }
}

extern "C" void fn_8005BA54(void* dst, void* self) {
    addRefAll(self);
    fn_8002878C(dst, *(igS32*)((char*)self + 8), *(void***)((char*)self + 0x10));
}
