#ifndef IG_OBJECT_H
#define IG_OBJECT_H

/* ============================================================================
 * include/ig/ig_object.h - Alchemy object model: igObject, igMetaObject and
 * the reference-counting smart pointer. Layouts come from the retail code of
 * src/ig/ (offsets are what the compiled functions read and write); members
 * whose use is not understood are named by offset (_XX).
 *
 * Evidence tags: [GC] reproduced byte for byte by a matched unit in src/ig,
 *                [U]  read from the retail code but not yet reproduced.
 * ========================================================================== */

#include "ig/ig_types.h"

class igMemoryPool;
class igMetaObject;
class igMetaField;
class igObject;
class igContext;

typedef unsigned long igSize;

/* [GC] Global engine context: the retail code reads a pointer from
 * lbl_802329D0 and then these members. */
class igContext {
public:
    igU8  _00[0x34];
    void* _34;        /* argument of fn_800463D4 (meta registry) */
    igU8  _38[0x390 - 0x38];
    igU32 _390;       /* byte offset inside an object of the default-value slot */
};
extern "C" igContext* lbl_802329D0;

/* [GC] Reference-counted object base. Word at +4: flags in the upper 9 bits,
 * the reference count in the low 23 bits (mask 0x7FFFFF). Allocation goes
 * through fn_80058FD8 (size, pool) and fn_80059028 (free); fn_800590E4 runs
 * when the count reaches zero. */
extern "C" void  fn_800590E4(igObject* obj);

inline void* operator new(igSize, void* where) { return where; }

class igObject {
public:
    igObject();

    /* [GC] __nw__8igObjectFUlP12igMemoryPool (0x80058FD8) and
     * __dl__8igObjectFPv (0x80059028). */
    static void* operator new(igSize size, igMemoryPool* pool);
    static void operator delete(void* ptr);

    /* 18 virtual slots, vtable +0x08 .. +0x4C. Slots 0..16 are empty in
     * igObject itself; the retail code names none of them. */
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual igS32 vf04();
    virtual igS32 vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual igMetaObject* getMeta();

    void addRef() { _refCount++; }
    void release() {
        _refCount--;
        if ((_refCount & 0x7FFFFF) == 0)
            fn_800590E4(this);
    }

    igU32 _refCount;
};

/* [GC] Smart pointer with the retail copy/destroy sequences. */
template <class T>
class igRef {
public:
    igRef() : _p(0) {}
    igRef(T* p) : _p(p) { if (_p) _p->addRef(); }
    igRef(const igRef& o) : _p(o._p) { if (_p) _p->addRef(); }
    ~igRef() { if (_p) _p->release(); }
    T* _p;
};

/* [GC] Reference-counted string: the characters follow an 8-byte header
 * {block, count}; the block is freed by fn_8006BD54 when the count drops to 0. */
extern "C" void fn_8006BD54(void* block);
struct igStringHeader {
    void* block;
    igS32 count;
};
class igStringRef {
public:
    igStringRef() : _p(0) {}
    ~igStringRef() {
        if (_p) {
            igStringHeader* h = (igStringHeader*)(_p - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block);
        }
    }
    char* _p;
};

#endif /* IG_OBJECT_H */
