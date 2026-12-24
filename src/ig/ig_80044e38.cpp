// ig unit .text 0x80044E38-0x80044F80
// Engine unit (2 functions): read a field of an object by name, and the
// factory of a 0x14-byte named object (vtable lbl_801F7788). Equivalent C.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void* fn_80056688(void* meta, const char* name);
extern char __vt__13igNamedObject[];
extern char lbl_801F7788[];
}

extern "C" void* fn_80044E38(void* obj, const char* name) {
    if (!name)
        return 0;
    void* field = fn_80056688(((void* (*)(void*))VFN(obj, 0x4C))(obj), name);
    if (!field)
        return 0;
    return FLD(void*, obj, FLD(igU32, field, 8));
}

extern "C" igU32 fn_80044EA8() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        FLD(void*, obj, 0) = __vt__13igNamedObject;
        FLD(void*, obj, 8) = 0;
        FLD(void*, obj, 0) = lbl_801F7788;
    }
    igU32 value = FLD(igU32, obj, lbl_802329D0->_390);
    if (obj) {
        FLD(void*, obj, 0) = lbl_801F7788;
        FLD(void*, obj, 0) = __vt__13igNamedObject;
        ((igStringRef*)((igU8*)obj + 8))->~igStringRef();
        __dl__8igObjectFPv(obj);
    }
    return value;
}
