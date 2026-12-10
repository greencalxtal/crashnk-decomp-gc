// Engine unit .text 0x80058CAC..0x80058D54: fills the default value, size
// and field creator of a meta object the first time it is used
// (fn_80058CAC).
#include "ig/ig_object.h"
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_802337FC;
extern void fn_80059048();
}

extern "C" void fn_800567D0(void* a, void* b, void* c, void** d);

extern "C" void fn_80058CAC(void) {
    igMetaObject* meta = lbl_802337FC;
    if (meta->_flags & 4)
        return;
    igObject* obj = (igObject*)igObject::operator new(8, (igMemoryPool*)0);
    if (obj)
        obj = ::new ((void*)obj) igObject();
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    igObject::operator delete(obj);
    meta->_defaultValue = (igU32)value;
    meta->_54 = (igU32)&fn_80059048;
    meta->_size = 8;
    fn_800567D0(meta, (void*)&fn_80059048, meta, (void**)&lbl_802337FC);
}
