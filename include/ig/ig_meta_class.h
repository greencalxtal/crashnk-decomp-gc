#ifndef IG_META_CLASS_H
#define IG_META_CLASS_H

/* ============================================================================
 * include/ig/ig_meta_class.h - the helpers every <Class>_getMetaObject block of
 * the engine calls, on igMetaObject (ig/ig_object.h).
 *
 * Members are named by offset where their role is not understood. Evidence
 * tags as in ig_object.h.
 * ========================================================================== */

/* ig_meta_class.h and ig_meta_object.h spell fn_80057240 and fn_80057158
 * differently: the first one included declares them. */
#include "ig/ig_object.h"

typedef igRef<igMetaObject> igMetaObjectRef;
typedef igMetaObjectRef (*igMetaObjectGetter)();
typedef igMetaObject* (*igClassMetaGetter)();

/* [GC] Engine start-up once-guard called first by most getMetaObject blocks. */
extern "C" void fn_80028178();

#ifndef IG_META_OBJECT_H
/* [GC] Meta builder: see fn_80057240. `pStatic` is the class's static meta
 * pointer slot; arg9..arg13 come on the stack. */
extern "C" igMetaObjectRef fn_80057240(igU8 abstractFlag,
    igMetaObject** pStatic, igMetaObjectGetter parentGet,
    igClassMetaGetter parentClass, igClassMetaGetter ownClass,
    const char* name, igU32 size,
    igU32 (*defaultValue)(), igU32 a10, void (*fieldInit)(),
    void* a12, void** a13);
#endif

#ifndef IG_META_OBJECT_H
/* [GC] arkRegister-like: call a getMetaObject and run the per-class callbacks. */
extern "C" void fn_80057158(igMetaObjectGetter getter);
#endif

/* Field-list helpers used by the per-class field initialisers. */
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" igMetaField* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_800566BC(igMetaObject* meta, void* creators, igS32 count);
extern "C" void fn_80056738(igMetaObject* meta, void* names, void* slots,
                            void* offsets, igS32 first);
extern "C" void fn_80069550(igMetaField* field, igS32 value);

/* Field helpers used by the field initialisers that override a parent field. */
extern "C" igMetaField* fn_80056688(igMetaObject* meta, const char* name);
extern "C" void fn_800565F4(igMetaObject* meta, igS32 index, igMetaField* field);
extern "C" igObject* fn_8005A4DC(igObject* obj, igS32 flag);

/* Parent getters for classes derived directly from igObject. */
extern "C" igMetaObjectRef fn_80058D54();
extern "C" igMetaObject* fn_80010750();

#endif /* IG_META_CLASS_H */
