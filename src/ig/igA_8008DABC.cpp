// Engine unit .text 0x8008DABC..0x8008DC0C: write an attribute's parameters
// into a renderer, and read a renderer's parameters back into the attribute
// (2 functions). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine in configure.py.

#include "ig/ig_object.h"

typedef igF32 (*FnF)(void*);
typedef igS32 (*FnI)(void*);
typedef void (*FnVP)(void*, void*);

#define VT(obj) (*(void***)(obj))

extern "C" {
void fn_800E4818(void* arg, igS32 value);
void fn_800E47FC(void* arg, igF32 value);
void fn_800E4834(void* arg, void* value);
void fn_800E4888(void* arg, igF32 value);
void fn_800E48A4(void* arg, igF32 value);
}

struct EObj : igObject {
    igU32 _08;
    igS32 _0C;
    igF32 _10;
    igF32 _14;
    igF32 _18;
    igF32 _1C;
    igF32 _20;
    igF32 _24;
    igF32 _28;
};

extern "C" void fn_8008DABC(EObj* self, void* arg) {
    fn_800E4818(arg, self->_0C);
    fn_800E47FC(arg, self->_18);
    fn_800E4834(arg, &self->_1C);
    fn_800E4888(arg, self->_10);
    fn_800E48A4(arg, self->_14);
}

extern "C" void fn_8008DB2C(EObj* self, void* arg) {
    self->_0C = ((FnI)VT(arg)[0x3C8 / 4])(arg);
    self->_18 = ((FnF)VT(arg)[0x3C0 / 4])(arg);
    igF32 v[4];
    ((FnVP)VT(arg)[0x3D0 / 4])(arg, v);
    self->_1C = v[0];
    self->_20 = v[1];
    self->_24 = v[2];
    self->_28 = v[3];
    igF32 f = ((FnF)VT(arg)[0x3E0 / 4])(arg);
    self->_10 = ((FnF)VT(arg)[0x3D8 / 4])(arg);
    self->_14 = f;
}
