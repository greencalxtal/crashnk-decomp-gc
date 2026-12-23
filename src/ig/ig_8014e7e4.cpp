// Engine unit .text 0x8014E7E4..0x8014EB90: four functions of one scene-object
// family (vector setters, a list flush and an init that fills two vec tables).
// Equivalent C: the vtable calls are written as byte offsets (VSLOT) because the
// retail virtuals are not declared in this tree. Matching is not attempted.

#include "ig/ig_types.h"

#pragma auto_inline off

#ifndef NULL
#define NULL 0
#endif

extern "C" void fn_800590E4(void* p);
extern "C" void* fn_8005A8B4(void* self);
extern "C" void* fn_80098284(void* pool);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void* fn_8009768C(void* self, igS32 index);
extern "C" void fn_80058A54();
extern "C" void fn_8014E7E4(void* self, const igF32* vec);
extern "C" void fn_8014E830(void* self, const igF32* a, const igF32* b);
extern "C" void fn_8014E960(void* self, void* arg);
extern "C" void fn_8014EA8C(void* self);
extern "C" const igF32 lbl_801E7FA0;
extern "C" const igF32 lbl_801E8004;
extern "C" const igF32 lbl_80239ACC[];

/* Virtual slot at byte offset `off` of the object's vtable (retail vtable slots
 * are 4 bytes; the offsets are the retail ones, e.g. 0x50 is vf at +0x50). */
#define VSLOT(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))

/* Release of a counted object: count at +4, destroyed when the low 23 bits reach 0. */
static inline void igRelease(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 4);
        *rc = *rc - 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

/* Writes the vec of the scene object: x, y at +0xC/+0x10 and the constant at +0x14. */
extern "C" void fn_8014E7E4(void* self, const igF32* vec) {
    igF32* out = (igF32*)self;
    out[3] = vec[0];
    out[4] = vec[1];
    out[5] = lbl_801E7FA0;
    ((void (*)(void*, void*))VSLOT(self, 0x50))(self, (char*)self + 0xC);
}

/* Sends six values to the target at this->+0x2C->+0xC, slot 0xBC. */
extern "C" void fn_8014E830(void* self, const igF32* a, const igF32* b) {
    void* target = *(void**)((char*)*(void**)((char*)self + 0x2C) + 0xC);
    igF32 v[2];

    ((void (*)(void*, igS32, igS32, const igF32*))VSLOT(target, 0xBC))(target, 0, 0, a);
    ((void (*)(void*, igS32, igS32, const igF32*))VSLOT(target, 0xBC))(target, 0, 1, b);
    v[0] = b[0];
    v[1] = a[1];
    ((void (*)(void*, igS32, igS32, const igF32*))VSLOT(target, 0xBC))(target, 0, 2, v);
    ((void (*)(void*, igS32, igS32, const igF32*))VSLOT(target, 0xBC))(target, 0, 3, a);
    v[0] = a[0];
    v[1] = b[1];
    ((void (*)(void*, igS32, igS32, const igF32*))VSLOT(target, 0xBC))(target, 0, 4, v);
    ((void (*)(void*, igS32, igS32, const igF32*))VSLOT(target, 0xBC))(target, 0, 5, b);
}

/* Drops the list at this->+0x28 (release every entry, clear it), then reads the
 * meta of arg and stores its two words at +0x30/+0x34. */
extern "C" void fn_8014E960(void* self, void* arg) {
    igU8* list = (igU8*)*(void**)((char*)self + 0x28);
    igS32 count = *(igS32*)(list + 0x8);
    void** entries = *(void***)(list + 0x10);
    void* tmp;
    igS32 i;

    for (i = 0; i < count; i++)
        igRelease(entries[i]);
    count = *(igS32*)(list + 0x8);
    for (i = 0; i < count; i++)
        entries[i] = NULL;
    *(igS32*)(list + 0x8) = 0;

    tmp = fn_80098284(fn_8005A8B4(self));
    ((void (*)(void*, void*))VSLOT(tmp, 0x78))(tmp, arg);
    fn_8005B9F8(*(void**)((char*)self + 0x28), tmp);

    {
        igU8* meta = (igU8*)fn_8009768C(arg, 0);
        *(void**)((char*)self + 0x30) = *(void**)(meta + 0x8);
        *(void**)((char*)self + 0x34) = *(void**)(meta + 0xC);
    }
    igRelease(tmp);
}

/* Sets up the scene object: two flag calls on the target at +0x2C, then the
 * vec setters and the list hookup. */
extern "C" void fn_8014EA8C(void* self) {
    void* target;
    igU32 flags;
    igF32 vec14[2];
    igF32 vec12[2];

    fn_80058A54();
    flags = 0x10005;
    target = *(void**)((char*)self + 0x2C);
    ((void (*)(void*, igU32*, igS32, igS32, igS32))VSLOT(target, 0x74))(target, &flags, 6, 0, 0);
    target = *(void**)((char*)self + 0x2C);
    ((void (*)(void*, igS32, igS32, igS32))VSLOT(target, 0x90))(target, 3, 2, 0);
    ((void (*)(void*))VSLOT(self, 0x54))(self);

    vec14[0] = lbl_801E8004;
    vec14[1] = lbl_801E8004;
    fn_8014E7E4(self, vec14);

    vec12[0] = lbl_801E8004;
    vec12[1] = lbl_801E8004;
    fn_8014E830(self, lbl_80239ACC, vec12);

    fn_8005B9F8(*(void**)((char*)*(void**)((char*)self + 0x8) + 0x20), *(void**)((char*)self + 0x2C));
}
