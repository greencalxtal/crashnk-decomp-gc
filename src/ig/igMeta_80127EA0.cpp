// Engine unit .text 0x80127EA0..0x80128110: virtual method at vtable slot
// 0x4C of igSimpleUserInfo (retail fn_80127EA0, 1 function). It fills two
// arrays of 4x4 matrices from a source array: for every index from 1 to the
// count returned by the sibling virtual at slot 0x54 (which forwards all
// arguments), the destination matrix is either a copy of the source matrix or
// source * destination[parent], where parent is entry field +0xC (0 = copy).
// When entry field +0x10 is not -1, it also multiplies a running cursor
// matrix (self +0x14) by the new destination matrix into the third array at
// that index.
//
// When the optional mapping object (last-but-one argument) is present and
// has a non-zero count, each source matrix is first passed through a
// temporary: mapping entries whose field +8 equals the index may replace or
// premultiply/postmultiply the temporary with the matrix at +0x20 of the
// entry's object (field +0xC), selected by the entry's field +0x10
// (0 = premultiply, 1 = postmultiply, 2 = replace, 3 = replace keeping the
// translation). Before that, the mapping object's matrix is refreshed
// through virtual slots 0x5C (on the second argument, returning a 64-bit
// stamp in r3:r4) and 0x90 (on the entry object, taking that stamp; mwcc
// places a 64-bit second argument in r5:r6, leaving r4 holding the stamp's
// low word unused).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same instructions, calls
// and offsets; GC/2.7 colours self/parameters into different registers and
// adds one move in the slot-0x90 argument setup.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"
#include "ig/ig_vtable.h"

struct M44 {
    igF32 m[16];
};

struct Entry {
    void* _00;
    void* _04;
    igS32 field08;
    igS32 parent0C;
    igS32 field10;
};

struct MapEntry {
    void* _00;
    void* _04;
    igS32 field08;
    void* obj0C;
    igS32 type10;
};

struct Container {
    void* vptr;
    igU32 _04;
    igS32 count08;
    igS32 capacity0C;
    Entry** array10;
};

struct Self {
    void* vptr;
    igU32 _04;
    igU8 _08[8];
    Container* container10;
    void* cursor14;
    igS32 count18;
};

struct MapObj {
    void* vptr;
    igU32 _04;
    igS32 count08;
    igU32 _0C;
    MapEntry** array10;
};

// Views of the three vtables whose slots this method calls; the dummy
// virtuals place each target at its retail byte offset.
struct CountView {
    IG_MWCC_VT_HEADER();
    virtual void d008(); virtual void d00c(); virtual void d010(); virtual void d014();
    virtual void d018(); virtual void d01c(); virtual void d020(); virtual void d024();
    virtual void d028(); virtual void d02c(); virtual void d030(); virtual void d034();
    virtual void d038(); virtual void d03c(); virtual void d040(); virtual void d044();
    virtual void d048(); virtual void d04c(); virtual void d050();
    virtual igS32 v054(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7);
};

struct StampView {
    IG_MWCC_VT_HEADER();
    virtual void d008(); virtual void d00c(); virtual void d010(); virtual void d014();
    virtual void d018(); virtual void d01c(); virtual void d020(); virtual void d024();
    virtual void d028(); virtual void d02c(); virtual void d030(); virtual void d034();
    virtual void d038(); virtual void d03c(); virtual void d040(); virtual void d044();
    virtual void d048(); virtual void d04c(); virtual void d050(); virtual void d054();
    virtual void d058();
    virtual igU64 v05c();
};

struct UpdateView {
    IG_MWCC_VT_HEADER();
    virtual void d008(); virtual void d00c(); virtual void d010(); virtual void d014();
    virtual void d018(); virtual void d01c(); virtual void d020(); virtual void d024();
    virtual void d028(); virtual void d02c(); virtual void d030(); virtual void d034();
    virtual void d038(); virtual void d03c(); virtual void d040(); virtual void d044();
    virtual void d048(); virtual void d04c(); virtual void d050(); virtual void d054();
    virtual void d058(); virtual void d05c(); virtual void d060(); virtual void d064();
    virtual void d068(); virtual void d06c(); virtual void d070(); virtual void d074();
    virtual void d078(); virtual void d07c(); virtual void d080(); virtual void d084();
    virtual void d088(); virtual void d08c();
    virtual void v090(igU64 stamp);
};


extern "C" void fn_800A6E3C(M44* dst, M44* src);
extern "C" void fn_800A67F4(M44* out, M44* a, M44* b);
extern "C" void fn_800A68D8(M44* m, M44* b);
extern "C" void fn_800A6EE0(M44* m, igVec3f* t);
extern "C" void fn_800A6EFC(M44* m, igVec3f* t);

extern "C" void fn_80127EA0(void* selfArg, void* arg1, void* arg2, M44* src, M44* dst, M44* dst2, MapObj* map, void* arg7) {
    Self* self = (Self*)selfArg;
    igS32 count = ((CountView*)self)->v054(arg1, arg2, src, dst, dst2, map, arg7);
    M44* cursor = (M44*)self->cursor14;

    if (map == 0 || map->count08 == 0) {
        for (igS32 i = 1; i < count; i++) {
            Entry* entry = self->container10->array10[i];
            if (entry->parent0C == 0) {
                fn_800A6E3C(&dst[i], &src[i]);
            } else {
                fn_800A67F4(&dst[i], &src[i], &dst[entry->parent0C]);
            }
            if (entry->field10 != -1) {
                fn_800A67F4(&dst2[entry->field10], cursor, &dst[i]);
                cursor++;
            }
        }
        return;
    }

    igS32 mapCount = map->count08;
    for (igS32 i = 1; i < count; i++) {
        M44 temp;
        igVec3f trans;
        Entry* entry = self->container10->array10[i];
        fn_800A6E3C(&temp, &src[i]);
        for (igS32 j = 0; j < mapCount; j++) {
            MapEntry* ment = map->array10[j];
            if (i == ment->field08) {
                void* obj = ment->obj0C;
                igU64 stamp = ((StampView*)arg1)->v05c();
                ((UpdateView*)obj)->v090(stamp);
                M44* mat = (M44*)((char*)ment->obj0C + 0x20);
                if (ment->type10 == 2) {
                    fn_800A6E3C(&temp, mat);
                }
                if (ment->type10 == 3) {
                    fn_800A6EFC(&temp, &trans);
                    fn_800A6E3C(&temp, mat);
                    fn_800A6EE0(&temp, &trans);
                } else if (ment->type10 == 0) {
                    fn_800A68D8(&temp, mat);
                } else if (ment->type10 == 1) {
                    fn_800A67F4(&temp, &temp, mat);
                }
            }
        }
        if (entry->parent0C != 0) {
            fn_800A67F4(&dst[i], &temp, &dst[entry->parent0C]);
        } else {
            fn_800A6E3C(&dst[i], &temp);
        }
        if (entry->field10 != -1) {
            fn_800A67F4(&dst2[entry->field10], cursor, &dst[i]);
            cursor++;
        }
    }
}
