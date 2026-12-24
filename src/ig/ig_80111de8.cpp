// Engine unit .text 0x80111DE8..0x80112030: creates a temporary 0x2C-byte
// igNamedObject subclass, reads its default-value slot and destroys it. The
// vtables are retail .data, so the class is laid out by hand.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char __vt__13igNamedObject[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_80218628[];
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
    ~L3() { vt = lbl_802155B8; }
};
struct L4 : L3 {
    igU8 _24[4];
    igRef<igObject> _28;
    ~L4() { vt = lbl_80218628; }
};

extern "C" void* fn_80111DE8() {
    L4* obj = (L4*)igObject::operator new(0x2C, (igMemoryPool*)0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = __vt__13igNamedObject;
        obj->name._p = 0;
        obj->vt = lbl_80219D14;
        obj->_0C._p = 0;
        obj->_10._p = 0;
        obj->vt = lbl_80218990;
        obj->_1C._p = 0;
        obj->vt = lbl_802155B8;
        obj->_20._p = 0;
        obj->vt = lbl_80218628;
        obj->_28._p = 0;
    }
    /* As retail, the slot is read even when the allocation failed. */
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_80218628;
        obj->_28.~igRef<igObject>();
        obj->L3::~L3();
        igObject::operator delete(obj);
    }
    return result;
}
