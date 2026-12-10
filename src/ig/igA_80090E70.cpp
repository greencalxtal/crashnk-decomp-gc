// Engine unit .text 0x80090E70..0x800912B4: geometry attribute class
// registration, its meta-field factory, a render-object binder that pushes
// the attribute arrays into it, and the unbind (4 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

typedef void (*FnV)(void*);
typedef void (*FnVPPP)(void*, void*, void*);
typedef void (*FnVF)(void*, void*, igF32);
typedef void (*FnVIP)(void*, igS32, void*);
typedef void (*FnVVF)(void*, void*, igF32);
typedef void (*FnVVI)(void*, void*, igS32);

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igMetaObject* lbl_802394C0;
extern char lbl_802011B8[];
extern void* lbl_8023B010;
extern void* lbl_802392E0;
extern void* lbl_802394D8;
extern char lbl_802012F0[];
extern igContext* lbl_802329D0;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void* fn_800575B0(void* pool);
void fn_80045A94(void* field, igS32 value);
void fn_80031D30(void* field, const char* name);
void fn_8001F2FC(void* field, igS32 value);
void* fn_80054328(void* a, void* b, void* c, igS32 n);
void* fn_8009100C();

igS32 fn_800E1800(void* arg, igS32 value);
void fn_800E1C5C(void* arg, igS32 handle, void* p);
void fn_800E1BD4(void* arg, igS32 handle, void* p);
void fn_800E1C18(void* arg, igS32 handle, void* p);
void fn_800E1CA0(void* arg, igS32 handle, void* p);
void fn_800E1D6C(void* arg, igS32 handle, void* p);
void fn_800E1DF0(void* arg, igS32 handle, igF32 f);
void fn_800E1E18(void* arg, igS32 handle, igF32 f);
void fn_800E1E4C(void* arg, igS32 handle, void* p);
}

/* A registered meta field: only the bytes this unit writes. */
struct Field {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27;
    igU8 _28;
    igU8 _29[0x2C - 0x29];
    igU8 _2C;
    igU8 _2D[0x34 - 0x2D];
    void* _34;
    void* _38;
};

struct EObj : igObject {
    igU32 _08;
    igS32 _0C;
    igS32 _10;
    igU8 _14[0x5C - 0x14];
    igF32 _5C;
    igF32 _60;
    igU8 _64[0x8C - 0x64];
    igObject* _8C;
    igU8 _90;
    igU8 _91;
};

extern "C" void fn_80090E70() {
    igMetaObject* meta = lbl_802394C0;
    char* base = lbl_802011B8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 5);
    Field* f = (Field*)fn_80056674(meta, n);
    if (lbl_8023B010 == 0)
        lbl_8023B010 = fn_800575B0(lbl_802329D0->_34);
    f->_38 = lbl_8023B010;
    f->_26 = 0;
    f->_28 = 1;
    f->_27 = 1;
    f->_2C = 3;
    f = (Field*)fn_80056674(meta, n + 1);
    fn_80045A94(f, -1);
    f->_26 = 0;
    f->_28 = 4;
    f->_27 = 4;
    f->_2C = 3;
    f = (Field*)fn_80056674(meta, n + 2);
    if (lbl_802392E0 == 0)
        lbl_802392E0 = fn_800575B0(lbl_802329D0->_34);
    f->_38 = lbl_802392E0;
    f = (Field*)fn_80056674(meta, n + 3);
    fn_80031D30(f, base + 0xBC);
    f->_26 = 0;
    f->_34 = (void*)fn_8009100C;
    f = (Field*)fn_80056674(meta, n + 4);
    fn_8001F2FC(f, 1);
    fn_80056738(meta, base + 0x80, base + 0x94, base + 0xA8, n);
}

extern "C" void* fn_8009100C() {
    char* base = lbl_802012F0;
    if (lbl_802394D8 == 0)
        lbl_802394D8 = fn_80054328(base + 0x54, base + 0x3C, base + 0x48, 3);
    return lbl_802394D8;
}

/* Hands the attribute's arrays to the render object `arg`, re-binding the
 * object if its handle changed. */
extern "C" void fn_80091068(EObj* self, igObject* arg) {
    if (self->_10 == -1) {
        self->_10 = fn_800E1800(arg, self->_0C);
        if (arg)
            arg->addRef();
        if (self->_8C)
            self->_8C->release();
        self->_8C = arg;
        self->_90 = 1;
    }
    if (self->_91 == 0 || self->_90 != 0) {
        fn_800E1C5C(arg, self->_10, (void*)((char*)self + 0x20));
        fn_800E1BD4(arg, self->_10, (void*)((char*)self + 0x30));
        fn_800E1C18(arg, self->_10, (void*)((char*)self + 0x40));
        switch (self->_0C) {
        case 1:
            fn_800E1E4C(arg, self->_10, (void*)((char*)self + 0x64));
            break;
        case 2:
            fn_800E1DF0(arg, self->_10, self->_60);
            fn_800E1E18(arg, self->_10, self->_5C);
            fn_800E1E4C(arg, self->_10, (void*)((char*)self + 0x64));
            break;
        }
        self->_90 = 0;
    }
    switch (self->_0C) {
    case 0:
        fn_800E1CA0(arg, self->_10, (void*)((char*)self + 0x50));
        break;
    case 1:
        fn_800E1D6C(arg, self->_10, (void*)((char*)self + 0x14));
        break;
    case 2:
        fn_800E1CA0(arg, self->_10, (void*)((char*)self + 0x50));
        fn_800E1D6C(arg, self->_10, (void*)((char*)self + 0x14));
        break;
    }
}

extern "C" void fn_80091220(EObj* self) {
    if (self->_10 != -1 && self->_8C)
        ((FnV)VT(self->_8C)[0x128 / 4])(self->_8C);
    self->_10 = -1;
    if (self->_8C)
        self->_8C->release();
    self->_8C = 0;
    self->_90 = 1;
    self->_91 = 1;
}
