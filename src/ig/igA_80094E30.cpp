// Engine unit .text 0x80094E30..0x80095190: attribute registration with an
// identity matrix default, a render-state setup that binds a renderer's
// arrays, and a rebind from a renderer object (3 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

typedef void (*FnV)(void*);
typedef igS32 (*FnI)(void*);
typedef igS32 (*FnIV)(void*, igS32);
typedef void (*FnVIPP)(void*, igS32, igS32*, igS32*);

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igMetaObject* lbl_802395D0;
extern char lbl_80202578[];
extern igF32 lbl_801E6F60;
extern igF32 lbl_801E6F64;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800A9634(void* field, igF32* matrix);

igS32 fn_800B2590(void* arg);
void fn_800B1B34(void* arg, igS32 handle, igS32* a, igS32* b);
igS32 fn_800B2974(void* arg, igS32 handle);
igS32 fn_800B298C(void* arg, igS32 handle);
igS32 fn_800B29A4(void* arg, igS32 handle);
igS32 fn_800B29BC(void* arg, igS32 handle);
igS32 fn_800B1928(void* arg, igS32* values);
}

struct EObj : igObject {
    igU32 _08;
    igS32 _0C;
    igS32 _10;
    igS32 _14;
    igU8 _18;
    igU8 _19[3];
    igS32 _1C;
    igS32 _20;
    igS32 _24;
    igS32 _28;
    igS32 _2C;
    igS32 _30;
    igS32 _34;
    igS32 _38;
    igS32 _3C;
    igObject* _40;
};

extern "C" void fn_80094E30() {
    igMetaObject* meta = lbl_802395D0;
    char* base = lbl_80202578;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 1);
    void* field = fn_80056674(meta, n);
    igF32 a = lbl_801E6F60;
    igF32 b = lbl_801E6F64;
    igF32 m[20];
    m[0] = a;  m[1] = b;  m[2] = b;  m[3] = b;
    m[4] = a;  m[5] = b;  m[6] = b;  m[7] = b;
    m[8] = b;  m[9] = a;  m[10] = b; m[11] = b;
    m[12] = b; m[13] = b; m[14] = a; m[15] = b;
    m[16] = b; m[17] = b; m[18] = b; m[19] = a;
    fn_800A9634(field, &m[4]);
    fn_80056738(meta, base + 0x20, base + 0x24, base + 0x28, n);
}

/* Binds the renderer's array views into this attribute. */
extern "C" void fn_80094F20(EObj* self, igObject* arg) {
    if (self->_18 == 0)
        return;
    self->_1C = fn_800B2590(arg);
    if (self->_14 < 0) {
        if (self->_0C != 1) {
            igS32 v0, v1;
            fn_800B1B34(arg, self->_1C, &v0, &v1);
            self->_28 = v0;
            self->_2C = v1;
            self->_30 = fn_800B2974(arg, self->_1C);
            self->_34 = fn_800B298C(arg, self->_1C);
            self->_38 = fn_800B29A4(arg, self->_1C);
            self->_3C = fn_800B29BC(arg, self->_1C);
        }
        if (self->_0C == 2) {
            self->_14 = self->_1C;
        } else {
            igS32 values[7];
            values[0] = self->_24;
            values[1] = self->_28;
            values[2] = self->_2C;
            values[3] = self->_30;
            values[4] = self->_34;
            values[5] = self->_38;
            values[6] = self->_3C;
            self->_14 = fn_800B1928(arg, values);
        }
    }
    if (arg)
        arg->addRef();
    if (self->_40)
        self->_40->release();
    self->_40 = arg;
}

/* Reads the renderer's array descriptors into this attribute. */
extern "C" void fn_80095088(EObj* self, void* arg) {
    igS32 h = ((FnI)VT(arg)[0xBC / 4])(arg);
    self->_14 = ((FnI)VT(arg)[0xBC / 4])(arg);
    self->_30 = ((FnIV)VT(arg)[0xCC / 4])(arg, h);
    self->_34 = ((FnIV)VT(arg)[0xD0 / 4])(arg, h);
    self->_38 = ((FnIV)VT(arg)[0xD4 / 4])(arg, h);
    self->_3C = ((FnIV)VT(arg)[0xD8 / 4])(arg, h);
    igS32 a, b;
    ((FnVIPP)VT(arg)[0xC8 / 4])(arg, h, &a, &b);
    self->_28 = a;
    self->_2C = b;
}
