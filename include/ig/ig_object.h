#ifndef IG_OBJECT_H
#define IG_OBJECT_H

/* ============================================================================
 * include/ig/ig_object.h - Alchemy object base, reference counting, results.
 *
 * Evidence tags: [GC] verified by matching retail code in src/ig/.
 * Names that are not evident from strings are placeholders named after their
 * vtable offset (vf_0B4) or their field offset (_70): the offset is the
 * verified part.
 * ========================================================================== */

#include "ig/ig_types.h"

class igObject;

/* [GC] Destroys an object whose reference count dropped to zero
 * (retail fn_800590E4, outside the memory range). */
extern "C" void fn_800590E4(igObject* object);

/* [GC] Result returned by value from many engine methods. mwcc returns every
 * aggregate through a hidden pointer, so a callee sees (result*, this, ...).
 * kSuccess and kFailure are two globals of the engine. */
struct igResult {
    igU32 value;
    igResult() {}
    igResult(const igResult& other) : value(other.value) {}
};
extern "C" igResult lbl_802339D8; /* success */
extern "C" igResult lbl_802339DC; /* failure */

/* [GC] Alchemy object: vtable at +0, reference count at +4.
 * The count lives in the low 23 bits of _refCount (retail masks with
 * `clrlwi r0, r0, 9`); the high bits are flags. The object is destroyed by
 * fn_800590E4 when the masked count becomes zero.
 *
 * The retail vtable has 18 slots after two zero words; slot n sits at byte
 * offset 8 + 4 * n, so a call through `lwz r12, 0x78(r12)` is vf_078. None of
 * them is defined in this tree: the vtables are retail .data. */
class igObject {
public:
    virtual void vf_008();
    virtual void vf_00C();
    virtual void vf_010();
    virtual void vf_014();
    virtual void vf_018();
    virtual void vf_01C();
    virtual void vf_020();
    virtual void vf_024();
    virtual void vf_028();
    virtual void vf_02C();
    virtual void vf_030();
    virtual void vf_034();
    virtual void vf_038();
    virtual void vf_03C();
    virtual void vf_040();
    virtual void vf_044();
    virtual void vf_048();
    virtual void vf_04C();

    igU32 _refCount;

    void addRef() { _refCount++; }
    void release() {
        _refCount--;
        if ((_refCount & 0x7FFFFF) == 0)
            fn_800590E4(this);
    }
};

/* [GC] Base of the growable containers: element count at +8, capacity at +12.
 * fn_800281F0 reallocates the storage to `count` elements of `elementSize`
 * bytes (retail helper shared by every container). */
class igContainer : public igObject {
public:
    igS32 _08;
    igS32 _0C;
};
extern "C" void fn_800281F0(void* self, igS32 count, igS32 elementSize);

#endif /* IG_OBJECT_H */
