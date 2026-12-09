// Engine unit .text 0x8005DD0C..0x8005DDC4: creates the object for a class
// meta through its pool (or the default pool) and registers it
#include "ig/ig_meta_class.h"
// (1 function).
#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80233850;
void* fn_80058F80(igS32 size, void* pool, void* arg);
void* fn_8005DCD0(void* self);
void* fn_8005DC0C(void* self, void* meta, igS32 flag);
void fn_80058A78(void* object, void* meta);
}

extern "C" void* fn_8005DD0C(void* arg) {
    igMetaObject* meta = lbl_80233850;
    void* result;
    if (meta && (meta->_flags & 4)) {
        void* o = fn_80058F80(0x40, *(void**)((char*)meta + 0x20), arg);
        if (o)
            o = fn_8005DCD0(o);
        result = o;
        fn_80058A78(o, meta);
    } else {
        void* o = fn_80058F80(0x40, 0, arg);
        if (o)
            o = fn_8005DC0C(o, meta, 1);
        result = o;
    }
    return result;
}
