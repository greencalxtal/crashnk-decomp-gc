// Engine unit .text 0x800590E4..0x800591E4: igObject destruction: unregisters
// the instance from its meta object, runs the vtable teardown and releases
// the object's sub-objects.
#include "ig/ig_object.h"
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" void fn_80046208(void* list, igS32 index);
extern "C" void fn_800594B8(igObject* self);
extern "C" void fn_8005955C(igObject* self);
extern "C" void* fn_8005A608(igObject* self);
extern "C" void fn_8004B2E0(void* ptr);

extern "C" void fn_800590E4(igObject* object) {
    if (lbl_802329D0) {
        igMetaObject* meta = object->getMeta();
        if (meta) {
            meta->_instanceCount--;
            if (meta->_instances)
                fn_80046208(meta->_instances, meta->_instances->indexOf(object));
        }
        ((igObjectVt0*)object)->v0x040();
        ((igObjectVt0*)object)->v0x024();
        ((igObjectVt0*)object)->v0x02C();
        fn_800594B8(object);
        fn_8005955C(object);
        fn_8004B2E0(fn_8005A608(object));
    }
}
