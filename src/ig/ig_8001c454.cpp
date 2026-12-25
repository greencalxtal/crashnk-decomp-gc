// Engine unit .text 0x8001C454..0x8001C550: instance creation of
// igArenaMemoryPool (1 function): builds a pool, reads its default-value slot
// (context +0x390) and deletes it again. Retail name unknown; it keeps its
// fn_ symbol. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char __vt__igArenaMemoryPool[];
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
        _vt = __vt__igArenaMemoryPool;
    }
};

struct ArenaPool : PoolBase {
    igU8 _08[8];
    igRef<igObject> _10;
    igU8 _14[0x60 - 0x14];
    igRef<igObject> _60;
    igU8 _64[0x90 - 0x64];

    ArenaPool() {}
    ~ArenaPool() { _vt = __vt__igArenaMemoryPool; }
    static void* operator new(igSize size) { return fn_8004E088(size, 0, lbl_802334E4); }
    static void operator delete(void* p) { fn_8004E0AC(p); }
};

extern "C" void* fn_8001C454() {
    ArenaPool* pool = new ArenaPool;
    void* result = *(void**)((char*)pool + lbl_802329D0->_390);
    delete pool;
    return result;
}
