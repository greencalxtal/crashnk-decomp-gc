// ig unit .text 0x80116428-0x80116788
// Traversal handler of a group that builds and caches its bounding box.

#include "ig/ig_object.h"

#define VFN(obj, off) (*(void**)(*(char**)(obj) + (off)))

struct PtrList {
    igU8 _00[8];
    igS32 _08;
    igS32 _0C;
    igObject** _10;
};

struct M44 {
    igF32 m[16];
};

/* The traversal object handed to every node handler. */
struct Trav {
    void** vtable;
    igU32 refCount;
    igU8 _08;                          /* 0x08: per-node callback enabled */
    igU8 _09[3];
    igS32 (*_0C)(Trav*, igObject*);    /* 0x0C */
    igU8 _10[0x20 - 0x10];
    PtrList* _20;                      /* matrix stack (64-byte entries) */
    PtrList* _24;                      /* node stack */
};

extern "C" {
extern igMetaObject* lbl_80240A60;
void fn_8005B9F8(void* list, void* value);
igS32 fn_801153EC(void* self, void* node);
igS32 fn_801362B8(void* self, void* node);
void fn_800288A4(void* list, igS32 index);
}

/* Removes the top of the node stack and clears the freed slot. */
static inline void popNode(PtrList* s) {
    igS32 last = s->_08 - 1;
    igObject* p = s->_10[last];
    if (p)
        p->release();
    fn_800288A4(s, last);
    s->_10[s->_08] = 0;
}

/* Runs the optional callback. Returns 0 to stop here with 0, 2 with 2,
 * -1 to carry on with the node. */
static inline igS32 runCallback(Trav* self, igObject* node) {
    if (self->_08) {
        igS32 r = self->_0C(self, node);
        if (r == 1)
            return 0;
        if (r == 2 && node->getMeta() != lbl_80240A60)
            return fn_801362B8(self, node) == 2 ? 2 : 0;
    }
    return -1;
}

extern "C" {
extern igMetaObject* lbl_80239490;
extern const igF32 lbl_801E7C40; /* 1e20 */
extern const igF32 lbl_801E7C44; /* -1e20 */
igU8 fn_8005A5AC(void* obj, void* meta);
void* fn_800A22E0(void* pool);
}

struct Box : igObject {
    igF32 min[3]; /* 0x08 */
    igF32 max[3]; /* 0x14 */
};

struct Attr : igObject {
    igU32 _08;
    igObject* _0C;
};

struct GroupNode : igObject {
    igU8 _08[0x0C - 0x08];
    Box* _0C;
    igU8 _10[0x20 - 0x10];
    PtrList* _20;
};

extern "C" igS32 fn_80116428(Trav* self, GroupNode* node) {
    igS32 c = runCallback(self, node);
    if (c >= 0)
        return c;
    Box* bounds = node->_0C;
    if (!bounds) {
        igF32 minX = lbl_801E7C40, minY = lbl_801E7C40, minZ = lbl_801E7C40;
        igF32 maxX = lbl_801E7C44, maxY = lbl_801E7C44, maxZ = lbl_801E7C44;
        igU8 any = 0;
        igU32 n = node->_20->_08;
        for (igU32 i = 0; i < n; i++) {
            Attr* child = (Attr*)node->_20->_10[i];
            if (fn_8005A5AC(child, lbl_80239490)) {
                igU32 flags = *((igU32* (*)(void*))VFN(child->_0C, 0x58))(child->_0C);
                if (((flags >> 8) & 0xF) == 0 && ((flags >> 4) & 0xF) == 0) {
                    igF32 lo[3], hi[3];
                    any = 1;
                    ((void (*)(void*, igF32*, igF32*))VFN(child, 0x7C))(child, lo, hi);
                    if (lo[0] < minX) minX = lo[0];
                    if (hi[0] > maxX) maxX = hi[0];
                    if (lo[1] < minY) minY = lo[1];
                    if (hi[1] > maxY) maxY = hi[1];
                    if (lo[2] < minZ) minZ = lo[2];
                    if (hi[2] > maxZ) maxZ = hi[2];
                }
            }
        }
        if (any) {
            Box* box = (Box*)fn_800A22E0(0);
            box->min[0] = minX;
            box->min[1] = minY;
            box->min[2] = minZ;
            box->max[0] = maxX;
            box->max[1] = maxY;
            box->max[2] = maxZ;
            igRef<Box> ref(box);
            if (node->_0C)
                node->_0C->release();
            node->_0C = ref._p;
            bounds = ref._p;
        }
    }
    igS32 r = 0;
    if (bounds) {
        fn_8005B9F8(self->_24, node);
        r = fn_801153EC(self, node);
        popNode(self->_24);
    }
    return r == 2 ? 2 : 0;
}
