// Engine unit .text 0x80059048..0x800590E4: allocates and constructs an
// 8-byte object, choosing the constructor from a meta object flag.
#include "ig/ig_meta_class.h"

extern "C" igMetaObject* lbl_802337FC;
extern "C" void* fn_80058F80(igU32 size, void* pool, void* arg);
extern "C" void* fn_8005895C(void* self, void* meta);
extern "C" void* fn_800589A4(void* self, void* meta, igS32 one);

// The meta object members read here.
struct MetaExtra {
    igU8 _00[0x20];
    void* _20;
    igU32 _24;
};

extern "C" void* fn_80059048(void* arg) {
    if ((((MetaExtra*)lbl_802337FC)->_24 >> 2) & 1) {
        void* p = fn_80058F80(8, ((MetaExtra*)lbl_802337FC)->_20, arg);
        if (p)
            p = fn_8005895C(p, lbl_802337FC);
        return p;
    }
    void* p = fn_80058F80(8, 0, arg);
    if (p)
        p = fn_800589A4(p, lbl_802337FC, 1);
    return p;
}
