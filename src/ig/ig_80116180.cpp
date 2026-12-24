// ig unit .text 0x80116180-0x80116418
// Traversal handlers for two node classes.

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
void fn_8013ED60(void* list, void* matrix);
void fn_800A6E3C(void* dst, void* src);
}

struct ListNode : igObject {
    igU8 _08[0x1C - 0x08];
    PtrList* _1C;
};

struct XfNode : igObject {
    igU8 _08[0x20 - 0x08];
    M44 _20;
};

extern "C" igS32 fn_80116180(Trav* self, ListNode* node) {
    igS32 n = node->_1C ? node->_1C->_08 : 0;
    if (n == 0)
        return 0;
    fn_8005B9F8(self->_24, node);
    igS32 r = fn_801153EC(self, node);
    if (!r)
        r = fn_801362B8(self, node);
    popNode(self->_24);
    return r == 2 ? 2 : 0;
}

extern "C" igS32 fn_80116274(Trav* self, XfNode* node) {
    igS32 c = runCallback(self, node);
    if (c >= 0)
        return c;
    igU64 key = ((igU64 (*)(Trav*))VFN(self, 0x5C))(self);
    ((void (*)(void*, igU64))VFN(node, 0x90))(node, key);
    fn_8005B9F8(self->_24, node);
    igS32 r = fn_801153EC(self, node);
    if (!r) {
        fn_8013ED60(self->_20, &node->_20);
        r = fn_801362B8(self, node);
        /* pop by value: the popped matrix is copied out and unused */
        M44 top;
        PtrList* s = self->_20;
        s->_08--;
        fn_800A6E3C(&top, (M44*)s->_10 + s->_08);
    }
    popNode(self->_24);
    return r == 2 ? 2 : 0;
}
