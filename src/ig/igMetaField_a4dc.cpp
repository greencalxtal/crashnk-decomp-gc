// Engine unit .text 0x8005A4DC..0x8005A648: meta field helpers.
#include "ig/ig_twins.h"
#include "ig/ig_vtable.h"

extern "C" void* fn_8005A8B4(void* self);
extern "C" void fn_8005A488(void*, void*, igS32);

extern "C" igMetaField* fn_8005A4DC(void* field, igU32 flag) {
    void* object = fn_800561D8((igMetaObject*)((igObjectVt0*)field)->v0x04C(),
                               fn_8005A8B4(field));
    fn_8005A488(object, field, (igS32)flag);
    return (igMetaField*)object;
}

extern "C" void* fn_8005A548(void* self, void* pool, igS32 flag) {
    void* object = fn_800561D8((igMetaObject*)((igObjectVt0*)self)->v0x04C(), pool);
    fn_8005A488(object, self, flag);
    return object;
}

extern "C" igS32 fn_8005A5AC(void* self, void* target) {
#ifdef PORT
    if (!self) return 0;
#endif
    void* p = ((igObjectVt0*)self)->v0x04C();
    while (p) {
        if (p == target)
            return 1;
        p = *(void**)((char*)p + 0x38);
    }
    return 0;
}

extern "C" igS32 fn_8005A608(void* self) {
#ifdef PORT
    if (!self) return 0;
#endif
    return (igS32)(igU32)self - *(igS32*)((char*)((igObjectVt0*)self)->v0x04C() + 0x20);
}
