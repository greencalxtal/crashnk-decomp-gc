// Engine unit .text 0x8009C84C..0x8009C934: creates an igObject-derived
// instance, initialises two 4x4 matrices and reads the context slot at +0x390
// through it before destroying the temporary (1 function). Reconstructed from
// the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

typedef igF32 f32;
typedef igU8 u8;

struct M44 {
    f32 m[16];
};

extern "C" {
extern char lbl_801FEB08[];
extern char lbl_801FE974[];
extern char lbl_802044B8[];
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __dl__8igObjectFPv(void* self);
void __ct__8igObjectFv(void* self);
void fn_800A66FC(M44* m);
}

struct Members {
    u8 _00[0x18];
    igRef<igObject> _18;
};

extern "C" void* fn_8009C84C() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x9C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)lbl_801FEB08;
        *(void**)obj = (void*)lbl_801FE974;
        *(void**)obj = (void*)lbl_802044B8;
        ((Members*)obj)->_18._p = 0;
        fn_800A66FC((M44*)((char*)obj + 0x1C));
        fn_800A66FC((M44*)((char*)obj + 0x5C));
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = (void*)lbl_802044B8;
        ((Members*)obj)->_18.~igRef<igObject>();
        __dl__8igObjectFPv(obj);
    }
    return result;
}

#ifndef PORT
// 0x8009C934: registers the vertex blend matrix list attribute class.
extern "C" {
void fn_80057158(void (*getMetaObject)(igMetaObject**));
void igVertexBlendMatrixListAttr_getMetaObject(igMetaObject** out);
}

extern "C" void fn_8009C934() {
    fn_80057158(igVertexBlendMatrixListAttr_getMetaObject);
}
#endif
