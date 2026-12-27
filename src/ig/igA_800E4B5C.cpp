// Engine unit .text 0x800E4B5C..0x800E54D0: render-state object (19 functions).
//
// The object owns a render object at +0x188 and three meta fields looked up by
// name at +0x18C/+0x190/+0x194 (their +8 word is an instance offset inside the
// render object). The +0x18C byte is a state flag, +0x190 a word whose 0x400
// bit is set, and +0x194 the point-size float slot (written by fn_800E50CC).
// The +0x18 handle is a refcounted render object whose vtable forwards the
// six per-element calls at 0x68/0x6C/0x98/0x9C/0xA0/0xA4. +0x24 is a mode
// (0/1 select different point/texture paths), +0x20 a dirty flag, +0x130 the
// dither enable and +0x6A8/+0x6A9 the destination-alpha enable/alpha.
//
// Reconstructed from the retail disassembly. Calls through the render
// object's vtable go through a slot view (vptr points at the first table
// word, so a slot at byte offset N is word N/4 of the raw table).
//
// Flags (cflags_engine, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_object.h"
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

// Raw vtable view: vptr points at the first table word, slot at byte N is
// word N/4.
struct Vtbl {
    void* word[0x400 / 4];
};

#define VSLOT(obj, off) (((Vtbl*)*(void**)(obj))->word[(off) / 4])

// Function-pointer shapes of the slots called here.
typedef void (*VFn)(void*);
typedef void* (*VFnP)(void*);
typedef void* (*VFnPu)(void*, u32);
typedef void (*VFnIP)(void*, int);
typedef u32 (*VFnIPu)(void*, int);
typedef void (*VFnII)(void*, int, void*);
typedef void (*VFnIuI)(void*, u32, int);
typedef void (*VFnPI)(void*, void*);
typedef void (*VFnPII)(void*, void*, void*);
typedef void (*VFnIPI)(void*, int, void*);
typedef void (*VFnPPP)(void*, u32, u32*, u32*);
typedef void (*VFnPPuu)(void*, u32, u32, u32);
typedef void (*VFnIII)(void*, int, void*, void*);
typedef void (*VFnIIIi)(void*, int, int, int);
typedef void (*VFnIIiP)(void*, int, int, void*);
typedef void* (*VFnPIII)(void*, int, int, int);
typedef void (*VFnIIII)(void*, int, int, int, void*);
typedef void (*VFnIPIPP)(void*, int, void*, void*, void*);

// Three-argument view of the handle vtable (slots up to 0xC4).
class HandleVt3 {
public:
    virtual void* v0x008(void* a, void* b, void* c);
    virtual void* v0x00C(void* a, void* b, void* c);
    virtual void* v0x010(void* a, void* b, void* c);
    virtual void* v0x014(void* a, void* b, void* c);
    virtual void* v0x018(void* a, void* b, void* c);
    virtual void* v0x01C(void* a, void* b, void* c);
    virtual void* v0x020(void* a, void* b, void* c);
    virtual void* v0x024(void* a, void* b, void* c);
    virtual void* v0x028(void* a, void* b, void* c);
    virtual void* v0x02C(void* a, void* b, void* c);
    virtual void* v0x030(void* a, void* b, void* c);
    virtual void* v0x034(void* a, void* b, void* c);
    virtual void* v0x038(void* a, void* b, void* c);
    virtual void* v0x03C(void* a, void* b, void* c);
    virtual void* v0x040(void* a, void* b, void* c);
    virtual void* v0x044(void* a, void* b, void* c);
    virtual void* v0x048(void* a, void* b, void* c);
    virtual void* v0x04C(void* a, void* b, void* c);
    virtual void* v0x050(void* a, void* b, void* c);
    virtual void* v0x054(void* a, void* b, void* c);
    virtual void* v0x058(void* a, void* b, void* c);
    virtual void* v0x05C(void* a, void* b, void* c);
    virtual void* v0x060(void* a, void* b, void* c);
    virtual void* v0x064(void* a, void* b, void* c);
    virtual void* v0x068(void* a, void* b, void* c);
    virtual void* v0x06C(void* a, void* b, void* c);
    virtual void* v0x070(void* a, void* b, void* c);
    virtual void* v0x074(void* a, void* b, void* c);
    virtual void* v0x078(void* a, void* b, void* c);
    virtual void* v0x07C(void* a, void* b, void* c);
    virtual void* v0x080(void* a, void* b, void* c);
    virtual void* v0x084(void* a, void* b, void* c);
    virtual void* v0x088(void* a, void* b, void* c);
    virtual void* v0x08C(void* a, void* b, void* c);
    virtual void* v0x090(void* a, void* b, void* c);
    virtual void* v0x094(void* a, void* b, void* c);
    virtual void* v0x098(void* a, void* b, void* c);
    virtual void* v0x09C(void* a, void* b, void* c);
    virtual void* v0x0A0(void* a, void* b, void* c);
    virtual void* v0x0A4(void* a, void* b, void* c);
    virtual void* v0x0A8(void* a, void* b, void* c);
    virtual void* v0x0AC(void* a, void* b, void* c);
    virtual void* v0x0B0(void* a, void* b, void* c);
    virtual void* v0x0B4(void* a, void* b, void* c);
    virtual void* v0x0B8(void* a, void* b, void* c);
    virtual void* v0x0BC(void* a, void* b, void* c);
    virtual void* v0x0C0(void* a, void* b, void* c);
    virtual void* v0x0C4(void* a, void* b, void* c);
};

// Refcounted engine object (vtable +0, reference count +4) with the retail
// addRef/release sequences.
class EngineObject : public igObject {
public:
    void addRef() { _refCount++; }
    void release() {
        _refCount--;
        if ((_refCount & 0x7FFFFF) == 0)
            fn_800590E4(this);
    }
};

// The object at +0x18 of the render-state object.
class RenderHandle : public EngineObject {
public:
    igU8 _08[0xC];
    igU32 _14;  // flags: bit 0x20 = ready
};

// A meta field of the render object; +8 is the instance offset.
class MetaField : public EngineObject {
public:
    igU32 _08;
};

// The render-state object itself.
struct RenderState {
    void* vptr;           // 0x000
    u32 _04;              // 0x004
    u8 _08[0x10];         // 0x008
    RenderHandle* handle; // 0x018
    f32 pointSize;        // 0x01C
    u8 dirty;             // 0x020
    u8 _21[3];            // 0x021
    s32 mode;             // 0x024
    u8 _28[0x130 - 0x28];  // 0x028
    u8 dither;            // 0x130
    u8 _131[0x188 - 0x131];// 0x131
    igObject* renderObj;  // 0x188
    MetaField* field18C;  // 0x18C
    MetaField* field190;  // 0x190
    MetaField* field194;  // 0x194
    u8 _198[4];           // 0x198
    u32 texOffset;        // 0x19C
    u8 texEnabled;        // 0x1A0
    u8 _1A1[3];           // 0x1A1
    u32 texCoord;         // 0x1A4
    u8 pointSizeSaved;    // 0x1A8
    u8 _1A9[3];           // 0x1A9
    u32 texOffsetSaved;   // 0x1AC
    u8 texBlock[0x40];    // 0x1B0
    u32 field1F0;         // 0x1F0
    u32 field1F4;         // 0x1F4
    u8 field1F8;          // 0x1F8
    u8 _1F9[0x6A8 - 0x1F9];// 0x1F9
    u8 dstAlphaEnable;    // 0x6A8
    u8 dstAlpha;          // 0x6A9
};

// Retail functions this unit calls.
extern "C" {
extern f32 lbl_801E7508;  // 1.0f-ish point-size scale
extern f32 lbl_801E750C;  // point-size scale
extern char lbl_802128C0[];   // three meta field names, 0x10 apart
extern f32 lbl_80239A30[];    // texture offset table
extern f32 lbl_80239ACC[];    // two default floats

void GXSetDstAlpha(u8 enable, u8 alpha);
void GXSetDither(u8 dither);
void GXGetPointSize(u8* pointSize, u32* texOffsets);
void GXSetPointSize(u32 pointSize, u32 texOffsets);
void GXEnableTexOffsets(u32 coord, u8 lineEnable, u8 pointEnable);

void fn_800590E4(igObject* object);
void fn_800D52CC(void* self, int value);
void fn_800D52D4(void* self, void* obj, int a, int b, u32 flags);
void fn_800D552C(void* self);
void fn_800D5650(void* self);
void fn_800D56F4(void* self, int a, int b);
void fn_800D6044(void* self, int index, void* out);
void fn_800D6084(void* self, int index, void* out);
void fn_800D60C4(void* self, int index, void* out);
void fn_800D6128(void* self, int index, void* out);
void fn_800D618C(void* self, int index, void* value);
void fn_800D61C0(void* self, int index, void* value);
void fn_800D61F4(void* self, int a, int b, int c);
void fn_800D635C(void* self, int a, int b, f32* out);
void* fn_800D63C0(void* self, int a, int b, int c);
}

// Refcounted assignment: addRef new, release old, store (retail order).
template <class T>
static inline void assignRef(T*& slot, T* obj) {
    if (obj)
        obj->addRef();
    if (slot)
        slot->release();
    slot = obj;
}

extern "C" {

void fn_800E4B5C(RenderState* self, u32 enable, u8 alpha) {
    u8 e = (u8)enable;
    self->dstAlphaEnable = e;
    self->dstAlpha = alpha;
    GXSetDstAlpha(e, alpha);
}

void fn_800E4B8C(RenderState* self, u8* enable, u8* alpha) {
    *enable = self->dstAlphaEnable;
    *alpha = self->dstAlpha;
}

void fn_800E4BA0(RenderState* self, u32 dither) {
    self->dither = dither;
    GXSetDither(dither);
}

void fn_800E4BC8(RenderState* self, igObject* renderObj) {
    char* names = lbl_802128C0;
    fn_800D52CC(self, (int)renderObj);
    self->renderObj = renderObj;
    assignRef(self->field18C,
              (MetaField*)fn_80056688(
                  (igMetaObject*)((igObjectVt0*)self->renderObj)->v0x04C(),
                  names + 0));
    assignRef(self->field190,
              (MetaField*)fn_80056688(
                  (igMetaObject*)((igObjectVt0*)self->renderObj)->v0x04C(),
                  names + 0x10));
    assignRef(self->field194,
              (MetaField*)fn_80056688(
                  (igMetaObject*)((igObjectVt0*)self->renderObj)->v0x04C(),
                  names + 0x20));
    self->texOffset = 5;
}

void fn_800E4D28(RenderState* self) {
    assignRef(self->handle, (RenderHandle*)((igObjectVt0*)self->renderObj)->v0x0E8());
    if (!(self->handle->_14 & 0x10)) {
        fn_800D552C(self);
        return;
    }
    if (self->mode == 1) {
        GXGetPointSize(&self->pointSizeSaved, &self->texOffsetSaved);
        GXSetPointSize((u32)(s32)(lbl_801E7508 * self->pointSize), self->texOffset);
        u32 bits = *(u32*)((igObjectVt0*)self->handle)->v0x058();
        if (((bits >> 16) & 0xF) == 0) {
            ((VFnII)VSLOT(self->renderObj, 0x330))(self->renderObj, 2, self->texBlock);
            ((VFnPPP)VSLOT(self->renderObj, 0x24C))(self->renderObj, self->texCoord,
                                         &self->field1F0, &self->field1F4);
            self->field1F8 =
                (u8)(u32)((VFnPu)VSLOT(self->renderObj, 0x338))(self->renderObj, self->texCoord);
            ((VFnPPP)VSLOT(self->renderObj, 0x248))(self->renderObj, self->texCoord, 0, 0);
            ((VFnII)VSLOT(self->renderObj, 0x31C))(self->renderObj, 2, lbl_80239A30);
            ((VFnIuI)VSLOT(self->renderObj, 0x334))(self->renderObj, self->texCoord, 1);
        }
        if (self->texEnabled)
            GXEnableTexOffsets(self->texCoord, 0, 1);
    } else {
        *(u8*)((char*)self->renderObj + self->field18C->_08) = 1;
        *(u32*)((char*)self->renderObj + self->field190->_08) |= 0x400;
    }
    self->dirty = 1;
}

void fn_800E4F2C(RenderState* self) {
    if (!(self->handle->_14 & 0x10)) {
        fn_800D5650(self);
        return;
    }
    self->dirty = 0;
    if (self->mode == 1) {
        GXSetPointSize(self->pointSizeSaved, self->texOffsetSaved);
        u32 bits = *(u32*)((igObjectVt0*)self->handle)->v0x058();
        if (((bits >> 16) & 0xF) == 0) {
            ((VFnII)VSLOT(self->renderObj, 0x31C))(self->renderObj, 2, self->texBlock);
            ((VFnPPuu)VSLOT(self->renderObj, 0x248))(self->renderObj, self->texCoord,
                                         self->field1F0, 0);
            ((VFnIuI)VSLOT(self->renderObj, 0x334))(self->renderObj, self->texCoord, self->field1F8);
        }
        if (self->texEnabled)
            GXEnableTexOffsets(self->texCoord, 0, 0);
    } else {
        *(u8*)((char*)self->renderObj + self->field18C->_08) = 0;
        *(u32*)((char*)self->renderObj + self->field190->_08) |= 0x400;
    }
}

void fn_800E504C(RenderState* self, int a, int b) {
    if (!(self->handle->_14 & 0x10)) {
        fn_800D56F4(self, a, b);
        return;
    }
    if (self->mode == 1)
        ((igObjectVt3*)self->renderObj)->v0x10C((void*)0, (void*)a, (void*)b);
    else
        ((igObjectVt3*)self->renderObj)->v0x10C((void*)0x3E8, (void*)a, (void*)b);
}

void fn_800E50CC(RenderState* self, f32 value) {
    f32 scaled;
    self->pointSize = value;
    scaled = lbl_801E750C * value;
    *(f32*)((char*)self->renderObj + self->field194->_08) = scaled;
}

void fn_800E50F0(RenderState* self, RenderHandle* handle, int a, int b, u32 flags) {
    assignRef(self->handle, handle);
    if ((u8)(u32)((igObjectVt*)self)->v0x0A8((void*)a)) {
        ((VFnIIII)VSLOT(handle, 0x54))(handle, a, b, flags | 0x10, self->renderObj);
    } else {
        fn_800D52D4(self, handle, a, b, flags & ~0x10);
    }
}

bool fn_800E51CC(RenderState* self, u32* bits) {
    if (self->mode == 0) {
        if (((*bits >> 16) & 0xF) != 0)
            return false;
    }
    if (self->mode == 1) {
        if (((*bits >> 20) & 0x3) != 0)
            return false;
    }
    return true;
}

void fn_800E5208(RenderState* self, int index, void* out) {
    RenderHandle* h = self->handle;
    if (h->_14 & 0x10)
        ((igObjectVt2*)h)->v0x068((void*)index, out);
    else
        fn_800D6044(self, index, out);
}

void fn_800E5250(RenderState* self, int index, void* out) {
    RenderHandle* h = self->handle;
    if (h->_14 & 0x10)
        ((igObjectVt2*)h)->v0x06C((void*)index, out);
    else
        fn_800D6084(self, index, out);
}

void fn_800E5298(RenderState* self, int index, void* out) {
    RenderHandle* h = self->handle;
    if (h->_14 & 0x10)
        ((igObjectVt2*)h)->v0x098((void*)index, out);
    else
        fn_800D60C4(self, index, out);
}

void fn_800E52E0(RenderState* self, int index, void* out) {
    RenderHandle* h = self->handle;
    if (h->_14 & 0x10)
        ((igObjectVt2*)h)->v0x09C((void*)index, out);
    else
        fn_800D6128(self, index, out);
}

void fn_800E5328(RenderState* self, int index) {
    RenderHandle* h = self->handle;
    if (h->_14 & 0x10)
        ((igObjectVt*)h)->v0x0A0((void*)index);
    else
        fn_800D618C(self, index, h);
}

void fn_800E5370(RenderState* self, int index, void* arg) {
    RenderHandle* h = self->handle;
    if (h->_14 & 0x10)
        ((igObjectVt2*)h)->v0x0A4((void*)index, arg);
    else
        fn_800D61C0(self, index, arg);
}

void fn_800E53B8(RenderState* self, u32 a, u32 b, u32 c) {
    if (self->handle->_14 & 0x10) {
        if (a == 0)
            ((HandleVt3*)self->handle)->v0x0BC((void*)0, (void*)b, (void*)c);
    } else {
        fn_800D61F4(self, a, b, c);
    }
}

void fn_800E540C(RenderState* self, u32 a, u32 b, f32* out) {
    if (self->handle->_14 & 0x10) {
        if (a == 0) {
            ((HandleVt3*)self->handle)->v0x0C0((void*)a, (void*)b, out);
        } else {
            out[0] = lbl_80239ACC[0];
            out[1] = lbl_80239ACC[1];
        }
    } else {
        fn_800D635C(self, a, b, out);
    }
}

void* fn_800E5474(RenderState* self, u32 a, u32 b, u32 c) {
    if (self->handle->_14 & 0x10) {
        if (a == 0)
            return ((HandleVt3*)self->handle)->v0x0C4((void*)a, (void*)b, (void*)c);
        return lbl_80239ACC;
    }
    return fn_800D63C0(self, a, b, c);
}

}
