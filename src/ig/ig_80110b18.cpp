// Engine unit .text 0x80110B18..0x80111128: constructor probe and destructors
// of a 0x88-byte igNamedObject subclass (vtables lbl_80218400 / lbl_80217D84).
// The vtables are retail .data, so the classes are laid out by hand.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char __vt__13igNamedObject[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_80217D84[];
extern char lbl_80218400[];
void __ct__8igObjectFv(void* self);
void* fn_80110D34(void* self, igS32 flags);
void* fn_80110C10(void* self, igS32 flags);
}

typedef igRef<igObject> Ref;

struct Named {
    void* vt;        // 0x00
    igU32 refCount;  // 0x04
    igStringRef name; // 0x08
    ~Named() { vt = __vt__13igNamedObject; }
};
struct L1 : Named {
    Ref _0C, _10;
    ~L1() { vt = lbl_80219D14; }
};
struct L2 : L1 {
    igU8 _14[8];
    Ref _1C;
    ~L2() { vt = lbl_80218990; }
};
struct Base : L2 {
    Ref _20, _24;
    igU8 _28[0x34 - 0x28];
    Ref _34;
    igU8 _38[8];
    Ref _40, _44;
    igU8 _48[4];
    Ref _4C, _50, _54, _58, _5C, _60, _64, _68, _6C;
};
struct Derived : Base {
    Ref _70;
    igU8 _74[4];
    Ref _78, _7C, _80;
};

extern "C" void* fn_80110B18() {
    Derived* o = (Derived*)igObject::operator new(0x88, (igMemoryPool*)0);
    if (o) {
        __ct__8igObjectFv(o);
        o->vt = __vt__13igNamedObject;
        o->name._p = 0;
        o->vt = lbl_80219D14;
        o->_0C._p = 0;
        o->_10._p = 0;
        o->vt = lbl_80218990;
        o->_1C._p = 0;
        o->vt = lbl_80217D84;
        o->_20._p = 0;
        o->_24._p = 0;
        o->_34._p = 0;
        o->_40._p = 0;
        o->_44._p = 0;
        o->_4C._p = 0;
        o->_50._p = 0;
        o->_54._p = 0;
        o->_58._p = 0;
        o->_5C._p = 0;
        o->_60._p = 0;
        o->_64._p = 0;
        o->_68._p = 0;
        o->_6C._p = 0;
        o->vt = lbl_80218400;
        o->_70._p = 0;
        o->_78._p = 0;
        o->_7C._p = 0;
        o->_80._p = 0;
    }
    /* As retail, the slot is read even when the allocation failed. */
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    fn_80110C10(o, 1);
    return result;
}

extern "C" void* fn_80110C10(void* self, igS32 flags) {
    Derived* o = (Derived*)self;
    if (o) {
        o->vt = lbl_80218400;
        o->_80.~Ref();
        o->_7C.~Ref();
        o->_78.~Ref();
        o->_70.~Ref();
        fn_80110D34(o, 0);
        if ((igS16)flags > 0)
            igObject::operator delete(o);
    }
    return o;
}

extern "C" void* fn_80110D34(void* self, igS32 flags) {
    Base* o = (Base*)self;
    if (o) {
        o->vt = lbl_80217D84;
        o->_6C.~Ref();
        o->_68.~Ref();
        o->_64.~Ref();
        o->_60.~Ref();
        o->_5C.~Ref();
        o->_58.~Ref();
        o->_54.~Ref();
        o->_50.~Ref();
        o->_4C.~Ref();
        o->_44.~Ref();
        o->_40.~Ref();
        o->_34.~Ref();
        o->_24.~Ref();
        o->_20.~Ref();
        o->L2::~L2();
        if ((igS16)flags > 0)
            igObject::operator delete(o);
    }
    return o;
}
