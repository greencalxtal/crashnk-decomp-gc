// Engine unit .text 0x8001E068..0x8001E15C: notify an owner and ask the
// context's object at +0x38 for its result (1 function). Retail name
// unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// The vtable slots after igObject's are counted with V(n): 0x54 owner method,
// 0x134 and 0xA4 on the context object, 0x44 on the global at lbl_802334F8.

#include "ig/ig_object.h"

extern "C" void fn_800326E4(void* a, void* b);
extern "C" void* fn_8005A8B4(void* p);
extern "C" void fn_80062F98(void* p);
extern "C" char lbl_801F0DF4[];
extern "C" char lbl_801F0DFC[];
extern "C" void* lbl_802334F8;

class Obj54 : public igObject {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23)
#undef V
    virtual void target(); // 0xB0
};

class ObjQ : public igObject {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23)
    V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35)
    V(36) V(37) V(38) V(39) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47)
    V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55) V(56)
#undef V
    virtual void* vf_134();
};

class ObjR : public igObject {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20)
#undef V
    virtual igResult vf_0A4(void* name);
};

class Obj44 {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14)
#undef V
    virtual void vf_044();
};

struct Self {
    char _00[0x54];
    Obj54* _54;
    char _58[0x71 - 0x58];
    igU8 _71;
};

extern "C" void fn_8001E068(Self* self) {
    if (self->_54) {
        self->_54->target();
        fn_800326E4(self->_54, lbl_801F0DF4);
    }
    if (self->_71) {
        ObjQ* p = *(ObjQ**)((char*)lbl_802329D0 + 0x38);
        ObjQ* q = p ? (ObjQ*)fn_8005A8B4(p) : 0;
        if (q) {
            ObjR* o = (ObjR*)q->vf_134();
            if (o) {
                igResult r = o->vf_0A4(lbl_801F0DFC);
            }
        }
        fn_80062F98(p);
        if (lbl_802334F8)
            ((Obj44*)lbl_802334F8)->vf_044();
    }
}
