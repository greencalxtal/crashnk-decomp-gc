// Engine unit .text 0x800941E8..0x80094420: class registration, a timed
// submit, a tracked object setter and two small accessors (5 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_meta_class.h"

typedef void (*FnV)(void*);
typedef igF32 (*FnF)(void*);
typedef void (*FnVuuipf)(void*, igU32, igU32, igS32*, igF32);

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igMetaObject* lbl_802395A0;
extern char lbl_80202148[];
}

struct EObj {
    igU8 _00[0xC];
    igU8 _0C;
    igU8 _0D[3];
    void* _10;
    igU32 _14;
    igU32 _18;
    igU8 _1C[4];
    igU32 _20;
    igU32 _24;
    igF32 _28;
    igF32 _2C;
};

extern "C" void fn_800941E8() {
    igMetaObject* meta = lbl_802395A0;
    char* base = lbl_80202148;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 1);
    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
}

extern "C" void fn_80094260(EObj* self, void* arg) {
    igS32 out;
    if (self->_0C != 0) {
        if (self->_24 == 0xFFFFFFFF && self->_20 == 0xFFFFFFFF) {
            self->_24 = *(igU32*)((char*)arg + 0x5C);
            self->_20 = *(igU32*)((char*)arg + 0x58);
        }
        self->_28 = (igF32)(igU32)(*(igU32*)((char*)arg + 0x5C) - self->_24) / 1e9f;
    }
    void* o = self->_10;
    ((FnVuuipf)VT(o)[0x64 / 4])(o, self->_14, self->_18, &out, self->_28 + self->_2C);
    if (out == 0) {
        o = self->_10;
        ((FnV)VT(o)[0x68 / 4])(o);
    }
}

extern "C" void fn_80094348(EObj* self, igObject* obj, igU32 a2, igU32 a3) {
    if (obj != 0)
        obj->addRef();
    if (self->_10)
        ((igObject*)self->_10)->release();
    self->_10 = obj;
    self->_18 = a3;
    self->_14 = a2;
}

extern "C" igS32 fn_800943C8(EObj* self) {
    void* o = self->_10;
    igF32 v = ((FnF)VT(o)[0x88 / 4])(o);
    return v >= self->_28;
}

struct FObj {
    igU8 _00[0x18];
    igF32 _18;
};

extern "C" igF32 fn_80094418(FObj* self) { return self->_18; }
