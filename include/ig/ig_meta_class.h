#ifndef IG_META_CLASS_H
#define IG_META_CLASS_H

/* ============================================================================
 * include/ig/ig_meta_class.h - igMetaObject (runtime meta class) and the
 * helpers every <Class>_getMetaObject block of the engine calls.
 *
 * Members are named by offset where their role is not understood. Evidence
 * tags as in ig_object.h.
 * ========================================================================== */

#include "ig/ig_object.h"

/* [GC] Growable pointer array (igObjectList-like): data at +8, count at +0xC. */
class igMetaList {
public:
    igU8   _00[8];
    void** _data;   /* +8 */
    igS32  _count;  /* +0xC */

    /* [GC] linear search, inlined as a CTR loop by the retail code */
    igS32 indexOf(void* p) const {
        void** d = _data;
        igS32 i;
        for (i = 0; i < _count; i++)
            if (d[i] == p)
                return i;
        return -1;
    }
};

/* [GC] Runtime class description. Built by fn_80057240 (the generic builder). */
class igMetaObject : public igObject {
public:
    igU8        _08[0x1A - 0x08];
    igU8        _abstract;       /* +0x1A: first argument of the builder */
    igU8        _1B[0x24 - 0x1B];
    igU32       _flags;          /* +0x24: 1 = parent set, 2 = fields done, 4 = ready, 8 = building */
    igMetaList* _fields;         /* +0x28 */
    igS32       _instanceCount;  /* +0x2C */
    igMetaList* _instances;      /* +0x30 */
    igU8        _34[0x48 - 0x34];
    igU32       _size;           /* +0x48: sizeof the described class */
    void      (*_postInit)(igMetaObject*); /* +0x4C */
    igU8        _50[4];
    igU32       _54;
    igU32       _getClassMeta;   /* +0x58: own class getter */
    igU8        _5C[4];
    igU32       _defaultValue;   /* +0x60: default content of the hidden slot */
};

typedef igRef<igMetaObject> igMetaObjectRef;
typedef igMetaObjectRef (*igMetaObjectGetter)();
typedef igMetaObject* (*igClassMetaGetter)();

/* [GC] Engine start-up once-guard called first by most getMetaObject blocks. */
extern "C" void fn_80028178();

/* [GC] Meta builder: see fn_80057240. `pStatic` is the class's static meta
 * pointer slot; arg9..arg13 come on the stack. */
extern "C" igMetaObjectRef fn_80057240(igU8 abstractFlag,
    igMetaObject** pStatic, igMetaObjectGetter parentGet,
    igClassMetaGetter parentClass, igClassMetaGetter ownClass,
    const char* name, igU32 size,
    igU32 (*defaultValue)(), igU32 a10, void (*fieldInit)(),
    void* a12, void** a13);

/* [GC] arkRegister-like: call a getMetaObject and run the per-class callbacks. */
extern "C" void fn_80057158(igMetaObjectGetter getter);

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
