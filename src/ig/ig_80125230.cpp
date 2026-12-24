// ig unit .text 0x80125230-0x801252E8 (5 functions): once-guard of two flags and the
// indexed readers of four lists of one engine object.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" {
extern igU8 lbl_80241B80;
extern igS8 lbl_80241B81;
}

template <class T>
struct List : igObject {
    igS32 count;  // +0x08
    igS32 _0C;
    T* data;  // +0x10
};

struct Matrix {
    float m[16];
};

struct Holder : igObject {
    igU8 _08[0x20 - 0x08];
    List<List<void*>*>* _20;
    igU8 _24[0x2C - 0x24];
    List<Matrix>* _2C;
    List<void*>* _30;
    List<igU32>* bits;  // +0x34
};

extern "C" void fn_80125230() {
    if (lbl_80241B81 == 0) {
        lbl_80241B81 = 1;
        lbl_80241B80 = 0;
    }
    if (lbl_80241B80 == 0)
        lbl_80241B80 = 1;
}

extern "C" void* fn_80125274(Holder* self, igS32 i, igS32 j) {
    return self->_20->data[i]->data[j];
}

extern "C" Matrix* fn_80125294(Holder* self, igS32 i) {
    return &self->_2C->data[i];
}

extern "C" void* fn_801252A8(Holder* self, igS32 i) {
    return self->_30->data[i];
}

extern "C" bool fn_801252BC(Holder* self, igU32 bit) {
    return (self->bits->data[bit >> 5] & (1 << (bit & 31))) != 0;
}
