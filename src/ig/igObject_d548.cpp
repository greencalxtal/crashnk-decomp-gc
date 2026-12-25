// Engine unit .text 0x8005D548..0x8005D798: object array helpers.
#include "ig/ig_twins.h"

extern "C" void fn_8005D484(void*, igS32, igObject*);

extern "C" igS32 fn_80060ED8(void* self, igObject** p, void* a3, void* a4, void* a5);
extern "C" void fn_80060E8C(void*, igS32);
extern "C" void* fn_8005A8B4(void* arg);

extern "C" void fn_8005D548(void* self, igObject* value) {
    igObject** slot = *(igObject***)((char*)self + 0x20);
    if (value)
        value->addRef();
    igObject* old = *slot;
    if (old)
        old->release();
    *slot = value;
}

extern "C" igS32 fn_8005D5B8(void* self, igObject** p, void* a3, void* a4, void* a5) {
    igS32 result = fn_80060ED8(self, p, a3, a4, a5);
    if (*(igU8*)((char*)self + 0x3C) || *(igU8*)((char*)self + 0x35)) {
        igObject* value = *p;
        if (value)
            value->addRef();
    }
    return result;
}

extern "C" void fn_8005D620(void* self, igS32 index) {
    if (*(igU8*)((char*)self + 0x34)) {
        igObject* object = (igObject*)fn_800561D8(
            *(igMetaObject**)((char*)self + 0x38), fn_8005A8B4((void*)index));
        fn_8005D484(self, index, object);
        if ((*(igU8*)((char*)self + 0x3C) || *(igU8*)((char*)self + 0x35)) && object)
            object->release();
    }
}

extern "C" void fn_8005D6CC(void* self, igS32 offset) {
    if (*(igU8*)((char*)self + 0x35)) {
        igObject* object = *(igObject**)((char*)offset + *(igS32*)((char*)self + 8));
        if (object)
            object->release();
    }
}

extern "C" void fn_8005D720(void* self, igS32 offset) {
    if (*(igU8*)((char*)self + 0x3C)) {
        igObject* object = *(igObject**)((char*)offset + *(igS32*)((char*)self + 8));
        if (object)
            object->release();
    }
    fn_80060E8C(self, offset);
}
