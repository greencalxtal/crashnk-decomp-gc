// Engine unit .text 0x80031EB0..0x80031F00: instantiate through the class meta
// when it is registered, else through the fallback creator (1 function).
// Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_meta_object.h"

extern "C" igMetaObject* lbl_80232C80;
extern "C" void* fn_800561D8(igMetaObject* meta, void* arg);
extern "C" void* fn_80031F3C(void* arg);

extern "C" void* fn_80031EB0(void* arg) {
    igMetaObject* meta = lbl_80232C80;
    if (meta != 0 && (meta->_24 & 4))
        return fn_800561D8(meta, arg);
    return fn_80031F3C(arg);
}
