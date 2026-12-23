// main_rel unit .text 0x2262A8-0x226614
// VV effect object: colour setters for the objects at +0x40 / +0x48, creation of
// the quad geometry (texture coordinates) and a registry check of the first item.
#include "rel/twins.h"
#include "ig/ig_vtable.h"

typedef float f32;

struct Ref226 {
    u32 f0;    // 0x00
    u32 refs;  // 0x04
};

struct List226 {
    u8 pad0[8];
    s32 count;    // 0x08
    u32 fC;       // 0x0C
    void** items; // 0x10
};

struct Self226 {
    u8 pad0[0x20];
    List226* list; // 0x20
    u8 pad24[0x40 - 0x24];
    void* f40;     // 0x40
    u8 pad44[4];
    void* f48;     // 0x48
};

struct Desc226 {
    u32 f0;     // 0x00
    u32 type;   // 0x04
    u32 f8;     // 0x08
    u32 fC;     // 0x0C
    char* data; // 0x10
    s32 stride; // 0x14
};

typedef void (*VtAlloc)(void*, void*, s32, s32, s32);
typedef void (*VtInt3)(void*, s32, s32, s32);
typedef void (*VtInt2)(void*, s32, s32);

extern "C" {
extern const f32 lbl_1_rodata_17958;
extern const f32 lbl_1_rodata_1795C;
extern s32 lbl_1_bss_58960;
extern void* lbl_1_bss_58950;
extern void fn_8011D09C(void* self);
extern void fn_8011CE18(void* self);
extern void fn_801115F0(void* self);
extern void* fn_8005A8B4(void* obj);
extern void* fn_1_1E8B78(void* pool);
extern void fn_800D84A4(void* desc);
extern void fn_1_1E92BC(void* geom, void* desc, s32 lock);
extern void fn_1_1E92FC(void* geom, void* desc, s32 flags);
extern void fn_1_1E933C(void* geom, s32 index);
extern u8 fn_8005A5AC(void* obj, void* meta);
extern void fn_800590E4(void* obj);
extern void fn_800288A4(void* list, s32 index);
extern void fn_8005B9F8(void* list, void* item);
}

static inline void release226(void* p) {
    Ref226* r = (Ref226*)p;
    if (r != 0) {
        u32 n = r->refs - 1;
        r->refs = n;
        if ((n & 0x7FFFFF) == 0) {
            fn_800590E4(r);
        }
    }
}

extern "C" void fn_1_2262A8(Self226* self) {
    f32 color[4];
    fn_8011D09C(self);
    f32 one = lbl_1_rodata_1795C;
    color[0] = one;
    color[1] = one;
    color[2] = one;
    color[3] = one;
    ((igObjectVt*)self->f40)->v0x074(color);
}

extern "C" void fn_1_226304(Self226* self) {
    f32 color[4];
    fn_8011D09C(self);
    f32 one = lbl_1_rodata_1795C;
    color[0] = one;
    color[1] = one;
    color[2] = one;
    color[3] = one;
    ((igObjectVt*)self->f48)->v0x074(color);
}

extern "C" void fn_1_226360(Self226* self) {
    u32 format;
    void* geom;
    Desc226 desc;

    fn_8011CE18(self);
    format = 0x10001; // retail builds this from three bitfield stores
    geom = fn_1_1E8B78(fn_8005A8B4(self));
    (*(VtAlloc*)(*(char**)geom + 0x74))(geom, &format, 4, 0, 0);
    (*(VtInt3*)(*(char**)geom + 0x90))(geom, 4, 1, 0);
    (*(VtInt2*)(*(char**)geom + 0x94))(geom, 0, 4);

    fn_800D84A4(&desc);
    desc.type = 3;
    desc.f0 = 0;
    desc.f8 = 0;
    desc.fC = *(u32*)(*(char**)((char*)geom + 0x34 + lbl_1_bss_58960 * 4) + 0xC);
    fn_1_1E92BC(geom, &desc, 1);

    f32 zero = lbl_1_rodata_17958;
    f32 one = lbl_1_rodata_1795C;
    ((f32*)desc.data)[0] = zero;
    ((f32*)desc.data)[1] = zero;
    ((f32*)(desc.data + desc.stride))[0] = one;
    ((f32*)(desc.data + desc.stride))[1] = zero;
    ((f32*)(desc.data + desc.stride * 2))[0] = zero;
    ((f32*)(desc.data + desc.stride * 2))[1] = one;
    ((f32*)(desc.data + desc.stride * 3))[0] = one;
    ((f32*)(desc.data + desc.stride * 3))[1] = one;

    fn_1_1E92FC(geom, &desc, 0);
    fn_1_1E933C(geom, -1);

    List226* list = self->list;
    while (list->count != 0) {
        release226(list->items[list->count - 1]);
        fn_800288A4(list, list->count - 1);
        list->items[list->count] = 0;
        list = self->list;
    }
    fn_8005B9F8(list, geom);
    release226(geom);
}

extern "C" void fn_1_226580(Self226* self) {
    fn_801115F0(self);
    Ref226* item = (Ref226*)self->list->items[0];
    if (item != 0) {
        item->refs = item->refs + 1;
    }
    if (item != 0) {
        fn_8005A5AC(item, lbl_1_bss_58950);
    }
    release226(item);
}
