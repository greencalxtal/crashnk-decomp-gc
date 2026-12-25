// ig unit .text 0x8004ABE0-0x8004ACDC
// Engine unit: instance creation of igMallocMemoryPool to read its
// default-value slot (like ig_8001c454.cpp).
#include "ig/ig_object.h"

extern "C" {
extern char __vt__igMallocMemoryPool[];
extern igMemoryPool* lbl_802334E4;
void* fn_8004E088(int size, int zero, igMemoryPool* pool);
void fn_8004E0AC(void* p);
void fn_800525D4(void* p); // igMemoryPool constructor
}

struct PoolBase {
    void* _vt;
    igU32 _refCount;
    PoolBase() {
        fn_800525D4(this);
        _vt = __vt__igMallocMemoryPool;
    }
};

struct MallocPool : PoolBase {
    igU8 _08[4];
    igRef<igObject> _0C;
    igU8 _10[0x44 - 0x10];
    igRef<igObject> _44;
    igU8 _48[0x68 - 0x48];

    MallocPool() {}
    ~MallocPool() { _vt = __vt__igMallocMemoryPool; }
    static void* operator new(igSize size) { return fn_8004E088(size, 0, lbl_802334E4); }
    static void operator delete(void* p) { fn_8004E0AC(p); }
};

extern "C" void* fn_8004ABE0() {
    MallocPool* pool = new MallocPool;
    void* result = *(void**)((char*)pool + lbl_802329D0->_390);
    delete pool;
    return result;
}
