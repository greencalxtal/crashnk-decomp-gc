#ifndef IG_META_OBJECT_H
#define IG_META_OBJECT_H

/* ============================================================================
 * include/ig/ig_meta_object.h - runtime class registration ("meta objects").
 *
 * Every Alchemy class has a static meta object slot, a `getMetaObject`
 * function that creates it through fn_80057240, a lazy `getMeta` accessor and
 * an `arkRegister` thunk. The shapes repeat for hundreds of classes
 * (src/ig/twins/*.tpl, include/ig/ig_twins.h).
 *
 * Evidence tags: [GC] verified by matching retail code in src/ig/.
 * ========================================================================== */

#include "ig/ig_object.h"

/* [GC] Smart pointer: the copy constructor increments the count of a non-null
 * target, the destructor decrements and releases (igObject::release). */
template <class T>
class igRef {
public:
    T* _p;

    igRef() : _p(0) {}
    igRef(T* p) : _p(p) {
        if (_p)
            _p->addRef();
    }
    igRef(const igRef& other) : _p(other._p) {
        if (_p)
            _p->addRef();
    }
    ~igRef() {
        if (_p)
            _p->release();
    }
};

/* [GC] Class description. Only the members the engine helpers read are
 * named: _24 bit 2 = "registered", _28 = the field list (data pointer at +8,
 * count at +0xC). Retail size is larger; no code here allocates one. */
class igMetaObject : public igObject {
public:
    igU8 _08[0x1C];
    igU32 _24;
    void* _28;
};

/* [GC] Meta system initialisation, called first by every getMetaObject
 * (retail fn_80028178, 0x70 bytes, lazy once-only setup). */
extern "C" void fn_80028178();

/* [GC] Creates and registers the meta object of one class
 * (retail fn_80057240, outside the memory range). `result` receives a counted
 * reference (the callee adds one). Arguments:
 *   abstract   0 for a concrete class
 *   slot       static slot that receives the meta object
 *   parent     the parent class getMetaObject
 *   hook       (data of the class, purpose unknown)
 *   getMeta    the class lazy accessor, stored at +0x58 of the meta object
 *   name       class name
 *   size       instance size
 *   create     instance creation function (stack argument 1)
 *   init       field initialisation function (stack argument 3)
 *   fields     field description table, usually 0 (stack argument 5)
 *
 * mwcc passes the hidden result pointer in r3, so retail's `igRef<>` return
 * value is spelled as an explicit pointer to the result slot: a real
 * destructor makes mwcc emit a weak out-of-line copy of it in every unit,
 * which scripts/verify_units.py counts as extra .text. */
extern "C" void fn_80057240(igMetaObject** result, igU8 abstract, igMetaObject** slot,
                            void (*parent)(igMetaObject**), igU32 (*hook)(),
                            igMetaObject* (*getMeta)(), const char* name, igU32 size,
                            void* create, void* unused1, void* init, void* unused2,
                            void* fields);

/* [GC] Registers a class by calling its getMetaObject (retail fn_80057158). */
extern "C" void fn_80057158(void (*getMetaObject)(igMetaObject**));

/* [GC] Places an instance of a class in a pool (retail fn_800561D8). */
extern "C" void* fn_800561D8(igMetaObject* meta, void* pool);

#endif /* IG_META_OBJECT_H */
