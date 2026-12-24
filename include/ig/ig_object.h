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

#ifdef PORT
/* The port compiles with a host C++ ABI whose operator new takes size_t;
 * on ILP32 both are 4 bytes, only the type name differs. */
typedef size_t igSize;
#else
typedef unsigned long igSize;
#endif

/* [GC] Global engine context: the retail code reads a pointer from
 * lbl_802329D0 and then these members. */
class igContext {
public:
    igU8  _00[0x30];
    void* _30;        /* head of the memory pool list (fn_8004FE60) */
    void* _34;        /* argument of fn_800463D4 (meta registry) / current pool */
    void* _38;        /* config source object handed to fn_80062054 */
    igU8  _3C[0x50 - 0x3C];
    void* _50;        /* settings loaded by fn_80050A68 */
    void* _54;
    void* _58;
    igU8  _5C;        /* memory pool list swapped flag (fn_8004FE60) */
    igU8  _5D[0x60 - 0x5D];
    void* _60;
    igU8  _64[0x70 - 0x64];
    igU8  _70;
    igU8  _71;
    igU8  _72;
    igU8  _73;
    igU8  _74;
    igU8  _75[0x78 - 0x75];
    igU32 _78;
    igU32 _7C;
    igU32 _80;
    igU32 _84;
    igU32 _88;
    igU8  _8C[0x390 - 0x8C];
    igU32 _390;       /* byte offset inside an object of the default-value slot */
};
extern "C" igContext* lbl_802329D0;

/* [GC] Destroys an object whose reference count dropped to zero
 * (retail fn_800590E4, outside the memory range). */
extern "C" void fn_800590E4(igObject* object);

inline void* operator new(igSize, void* where) { return where; }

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
    igObject();

    /* [GC] __nw__8igObjectFUlP12igMemoryPool (0x80058FD8) and
     * __dl__8igObjectFPv (0x80059028). */
    static void* operator new(igSize size, igMemoryPool* pool);
    static void operator delete(void* ptr);

    /* 18 virtual slots, vtable +0x08 .. +0x4C. Slots 0..16 are empty in
     * igObject itself; the retail code names none of them. On the port the
     * object is usually built by retail code and carries an mwcc vtable
     * (vptr = table start, slot n at 8 + 4n) while the host ABI reads slot m
     * at vptr + 4m from a vptr that points past two header words: two dummy
     * virtuals make m = n + 2, so every derived class lands on the retail
     * slot. The GameCube build is unchanged. */
#ifdef PORT
    virtual void _portHeader0();
    virtual void _portHeader1();
#endif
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

/* [GC] Runtime class description. Built by fn_80057240 (the generic builder).
 * Retail size is larger; no code here allocates one. */
class igMetaObject : public igObject {
public:
    igU8        _08[0x1A - 0x08];
    igU8        _abstract;       /* +0x1A: first argument of the builder */
    igU8        _1B[0x20 - 0x1B];
    igU32       _20;             /* +0x20: second argument of fn_80058F80 */
    union {
        igU32   _flags;          /* +0x24: 1 = parent set, 2 = fields done, 4 = ready, 8 = building */
        igU32   _24;             /* old name, still used by src/ig/ig_800fcb18.cpp */
    };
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

/* [GC] Base of the growable containers: element count at +8, capacity at +12.
 * fn_800281F0 reallocates the storage to `count` elements of `elementSize`
 * bytes (retail helper shared by every container). */
class igContainer : public igObject {
public:
    igS32 _08;
    igS32 _0C;
};
extern "C" void fn_800281F0(void* self, igS32 count, igS32 elementSize);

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
 * {block, count}; fn_8006BD54(block, header) frees it when the count drops to
 * 0. It reads the header from r4 (strlen(header+8), then frees the header),
 * so pass the header too: a one-argument declaration leaves r4 undefined. */
extern "C" void fn_8006BD54(void* block, void* header);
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
                fn_8006BD54(h->block, h);
        }
    }
    char* _p;
};

#endif /* IG_OBJECT_H */
