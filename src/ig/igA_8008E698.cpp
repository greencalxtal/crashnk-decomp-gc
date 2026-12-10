// Engine unit .text 0x8008E698..0x8008EB08: an engine attribute object with a
// lazily created render object (4 functions). Reconstructed from the retail
// disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igU32 lbl_80239490;
void fn_8005A8B4(void* obj);
igObject* fn_800DE390();
igObject* fn_800D6EAC();
igS32 fn_8008E644(void* self, igS32 index);
void fn_8008F3A8(void* self, igS32 index, igS32 value);
void fn_800B3BA8(void* ctx, igObject* obj);
void fn_800B3C20(void* ctx, void* obj);
void fn_800B3C90(void* ctx, igU32 value);
void fn_800B3D08(void* ctx, igS32 a, igS32 b, igS32 c);
void fn_800B3F70(void* ctx, igS32 a, igS32 b, igS32 c, igS32 d);
}

/* Source of the item count (+8) used by the loops below. */
struct ESrc {
    igU8 _00[8];
    igS32 _08;
};

/* The attribute object: igObject plus the members the four functions read. */
struct EObj : igObject {
    igS32 _08;       /* +0x08 */
    igObject* _0C;   /* +0x0C */
    igU32 _10;       /* +0x10 */
    igS32 _14;       /* +0x14 */
    igS32 _18;       /* +0x18 */
    igS32 _1C;       /* +0x1C */
    ESrc* _20;       /* +0x20 */
    igU8 _24[0xC];
    EObj* _30;       /* +0x30 */
};

extern "C" void fn_8008E698(EObj* self, igS32 a1, igS32 a2, igS32 a3, igS32 a4) {
    if (self->_0C == 0) {
        fn_8005A8B4(self);
        igObject* obj = fn_800DE390();
        if (obj)
            obj->addRef();
        if (self->_0C)
            self->_0C->release();
        self->_0C = obj;
        self->_0C->release();  /* the temporary reference, as in retail */
    }
    igObject* obj = self->_0C;
    ((void (*)(void*, igS32, igS32, igS32, igS32))(*(void***)obj)[0x54 / 4])(
        obj, a1, a2, a3, a4);
}

extern "C" void fn_8008E770(EObj* self, igU32 arg) {
    if (lbl_80239490 == arg && self->_20 != 0) {
        if (self->_30)
            self->_30->release();
        fn_8005A8B4(self);
        igObject* obj = fn_800D6EAC();
        if (obj)
            obj->addRef();
        if (self->_30)
            self->_30->release();
        self->_30 = (EObj*)obj;
        if (obj)
            obj->release();
        EObj* o = self->_30;
        ((void (*)(void*, igS32, igS32, igS32))(*(void***)o)[0x50 / 4])(
            o, self->_20->_08, 0x20, 0);
        for (igS32 i = 0; i < self->_20->_08; i++)
            fn_8008F3A8(self, i, fn_8008E644(self, i));
    }
}

extern "C" void fn_8008E8B8(EObj* self, void* ctx) {
    fn_800B3BA8(ctx, self->_0C);
    igU32 r26 = self->_10;
    igS32 r28 = self->_1C;
    igS32 r29 = self->_18;
    igS32 r25 = self->_14;
    EObj* r27 = self->_30;
    if (r26 != 0)
        fn_800B3C90(ctx, r26);
    if (r27 != 0) {
        igS32 r30, r31;
        if (r25 == 2) {
            r30 = 0;
            r31 = 1;
        } else if (r25 == 4) {
            r30 = 1;
            r31 = 2;
        } else if (r25 == 5) {
            r30 = 2;
            r31 = 2;
        } else {
            return;
        }
        if (r29 == 1) {
            igS32 n = ((igS32 (*)(void*, igS32))(*(void***)r27)[0x60 / 4])(r27, 0);
            fn_800B3D08(ctx, r25, n - r31, r28);
        } else if (r29 != 0) {
            fn_800B3C20(ctx, r27);
            fn_800B3F70(ctx, r30, r29, r28, 0);
        }
    } else {
        fn_800B3D08(ctx, r25, r29, r28);
    }
    if (r26 != 0)
        fn_800B3C90(ctx, 0);
}

extern "C" igS32 fn_8008E9F8(EObj* self, igS32 a1, igU32 a2, igS32 a3) {
    self->_14 = a1;
    self->_18 = a2;
    self->_1C = a3;
    igS32 mode = self->_14;
    if (mode == 4 || mode == 5 || mode == 2) {
        if (self->_30 == 0) {
            fn_8005A8B4(self);
            igObject* obj = fn_800D6EAC();
            if (obj)
                obj->addRef();
            if (self->_30)
                self->_30->release();
            self->_30 = (EObj*)obj;
            if (obj)
                obj->release();
        }
        EObj* o = self->_30;
        if ((igU32)o->_0C < a2)
            ((void (*)(void*, igU32, igS32, igS32))(*(void***)o)[0x50 / 4])(
                o, a2, 0x20, 0);
    }
    return 1;
}
