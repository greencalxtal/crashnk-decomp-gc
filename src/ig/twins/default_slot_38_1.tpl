//@ reference: fn_80071554
// Default-value slot of a 0x38-byte object with one string reference, built
// and destroyed in place; the constructor stores one vtable.
#include "ig/ig_object.h"
extern "C" {
extern void* ${s3}[];
extern void* ${s5}[];
extern void* ${s6}[];
void ${s2}(void*);
}

struct EngineObj38 {
    void** vtable;     // 0x00
    igU32 refCount;    // 0x04
    igU8 _08[0x04];
    char* str0C;       // 0x0C
    igU8 _10[0x28];
};

extern "C" igS32 ${name}() {
    EngineObj38* obj = (EngineObj38*)igObject::operator new(0x38, 0);
    if (obj != 0) {
        ${s2}(obj);
        obj->vtable = ${s3};
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        // inlined destructor chain: every base level tests `this` again
        obj->vtable = ${s3};
        if (obj != 0) {
            obj->vtable = ${s5};
            if (obj != 0) {
                char** str = &obj->str0C;
                obj->vtable = ${s6};
                if (str != 0 && obj->str0C != 0) {
                    igStringHeader* h = (igStringHeader*)(obj->str0C - 8);
                    if (--h->count == 0)
                        fn_8006BD54(h->block, h);
                }
            }
        }
        igObject::operator delete(obj);
    }
    return value;
}
