// Engine unit .text 0x80113CB0..0x80113EF8: creates a temporary 0x28-byte
// igNamedObject subclass, reads its default-value slot and destroys it. The
// vtables are retail .data, so the class is laid out by hand.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char __vt__13igNamedObject[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_80218B6C[];
extern char lbl_80218A98[];
void __ct__8igObjectFv(void* self);
igStringHeader* fn_800FA804(void* ref);
}

struct Str {
    char* _p;
    ~Str() {
        if (_p) {
            igStringHeader* h = fn_800FA804(this);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
    }
};

struct Named {
    void* vt;       // 0x00
    igU32 refCount; // 0x04
    Str name;       // 0x08
    ~Named() { vt = __vt__13igNamedObject; }
};
struct L1 : Named {
    igRef<igObject> _0C, _10;
    ~L1() { vt = lbl_80219D14; }
};
struct L2 : L1 {
    igU8 _14[8];
    igRef<igObject> _1C;
    ~L2() { vt = lbl_80218990; }
};
struct L3 : L2 {
    igRef<igObject> _20;
    ~L3() { vt = lbl_80218B6C; }
};
struct L4 : L3 {
    igRef<igObject> _24;
    ~L4() { vt = lbl_80218A98; }
};

extern "C" void* fn_80113CB0() {
    L4* obj = (L4*)igObject::operator new(0x28, (igMemoryPool*)0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = __vt__13igNamedObject;
        obj->name._p = 0;
        obj->vt = lbl_80219D14;
        obj->_0C._p = 0;
        obj->_10._p = 0;
        obj->vt = lbl_80218990;
        obj->_1C._p = 0;
        obj->vt = lbl_80218B6C;
        obj->_20._p = 0;
        obj->vt = lbl_80218A98;
        obj->_24._p = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_80218A98;
        obj->_24.~igRef<igObject>();
        obj->L3::~L3();
        igObject::operator delete(obj);
    }
    return result;
}
