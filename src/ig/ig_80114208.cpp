// Engine unit .text 0x80114208..0x8011442C: deleting destructor of an
// igNamedObject subclass with four owned references at +0x24..+0x30.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

#pragma always_inline on

extern "C" {
extern char __vt__13igNamedObject[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_8021B000[];
extern char lbl_8021B600[];
void __dl__8igObjectFPv(void* self);
}

struct Named {
    void* vt;         // 0x00
    igU32 refCount;   // 0x04
    igStringRef name; // 0x08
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
    igU8 _20[4];
    ~L3() { vt = lbl_8021B000; }
};
struct L4 : L3 {
    igRef<igObject> _24, _28, _2C, _30;
    ~L4() { vt = lbl_8021B600; }
};

extern "C" L4* fn_80114208(L4* self, short flag) {
    if (self != 0) {
        self->vt = lbl_8021B600;
        self->_30.~igRef<igObject>();
        self->_2C.~igRef<igObject>();
        self->_28.~igRef<igObject>();
        self->_24.~igRef<igObject>();
        self->L3::~L3();
        if (flag > 0)
            __dl__8igObjectFPv(self);
    }
    return self;
}
