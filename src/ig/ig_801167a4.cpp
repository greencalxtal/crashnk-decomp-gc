// ig unit .text 0x801167A4-0x80116938
// Draws a transform node: concatenates its matrix and recurses into its
// children, pushing the matrix for children of other classes.

#include "ig/ig_object.h"

#pragma auto_inline off

#define VFN(obj, off) (*(void**)(*(char**)(obj) + (off)))

struct M44 {
    igF32 m[16];
};

struct PtrList {
    igU8 _00[8];
    igS32 _08; /* count / capacity */
    igS32 _0C;
    igObject** _10;
    igS32 _14; /* used entries of a pool */
};

struct MatrixSource {
    igU8 _00[8];
    igS32 _08; /* byte offset of the matrix inside an object */
};

struct XfGroup : igObject {
    igU8 _08[0x1C - 0x08];
    PtrList* _1C;
    M44 _20;
    igU8 _60[0x6C - 0x60];
    M44 _6C;
    char* _AC;
};

struct DrawTrav {
    igU8 _00[0x34];
    void* _34;
    igU8 _38[0x48 - 0x38];
    PtrList* _48; /* matrix pool */
};

extern "C" {
extern igMetaObject* lbl_80240938;
extern MatrixSource* lbl_80242554;
void fn_800A66FC(void* m);
void fn_800A67F4(void* out, void* a, void* b);
void fn_8012E2EC(void* pool, void* callback);
void fn_80093924();
void fn_800F77D4(void* mgr, void* elem);
void fn_800F787C(void* mgr, void* elem);
void fn_80136080(void* self, void* value);
}

/* The fifth and sixth words are one 64-bit key passed through to vf 0x90. */
extern "C" void fn_801167A4(XfGroup* self, DrawTrav* trav, M44* parent, igU64 key) {
    ((void (*)(void*, void*, igU64))VFN(self, 0x90))(self, trav, key);
    M44 m;
    fn_800A66FC(&m);
    fn_800A67F4(&m, &self->_20, parent);
    fn_800A67F4(self->_AC + lbl_80242554->_08, &self->_6C, &m);
    igS32 n = self->_1C ? self->_1C->_08 : 0;
    for (igS32 i = 0; i < n; i++) {
        XfGroup* child = (XfGroup*)self->_1C->_10[i];
        igMetaObject* meta = lbl_80240938;
        if (child->getMeta() == meta) {
            fn_801167A4(child, trav, &m, key);
        } else {
            PtrList* pool = trav->_48;
            if (pool->_14 >= pool->_08)
                fn_8012E2EC(pool, (void*)fn_80093924);
            igObject* matrix = pool->_10[pool->_14++];
            ((void (*)(void*, M44*))VFN(matrix, 0x74))(matrix, &m);
            void* mgr = trav->_34;
            fn_800F77D4(mgr, matrix);
            fn_80136080(trav, child);
            fn_800F787C(mgr, matrix);
        }
    }
}
