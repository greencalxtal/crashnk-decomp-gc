// ig unit .text 0x801048C0-0x80105698: compiles a graph. The traversal
// (fn_80103CF0) walks it, then the collected nodes are copied, deduplicated
// and rewired into the graph object's lists.
#include "ig/ig_compile_graph.h"

/* Retail calls these functions, it never inlines them. */
#pragma auto_inline off

struct CgGraph : public igObject {
    igU32 _08;
    igObject* _0C;      /* bounds */
    igU8 _10[0x1C - 0x10];
    CgList* _1C;        /* input roots */
    CgList* _20;        /* flattened nodes */
    CgList* _24;
    CgList* _28;
    CgList* _2C;
    CgList* _30;
    igS32 _34;          /* sharing mode */
    CgList* _38;        /* slots of _20 that the attributes use */
    CgList* _3C;
    CgList* _40;        /* unique copies */
    CgList* _44;
    CgList* _48;
    igS32 _4C;
    igS32 _50;          /* result code */
    igObject* _54;
    CgList* _58;
};

struct CgGroup : public igObject {
    igU32 _08;
    CgList* _0C;        /* children */
};

/* Made by fn_80106464. */
struct CgBinding : public igObject {
    igObject* _08;
    void** _0C;         /* slot of _20 */
};

/* Also the traversal's attribute stack (_34), read through _14. */
struct CgSource : public igObject {
    igU8 _08[0x14 - 0x08];
    CgList* _14;
    CgList* _18;
};

struct CgBounds : public igObject {
    float _08[3];
    float _14[3];
};

extern "C" {
extern void* lbl_80239430;
extern void* lbl_802397C0;
extern void* lbl_80239330;
extern void* lbl_80239530;
extern void* lbl_80239578;
extern igU8 lbl_80216F58;
igU8 fn_8005A5AC(void* obj, void* meta);
igU8 fn_8005A1C0(void* element, void* key);
igObject* fn_8005A4DC(void* obj, igS32 flag);
CgTraversal* fn_80103CF0(void* pool);
CgBinding* fn_80106464(void* pool);
CgArray* fn_80089950(void* pool);
CgList* fn_801134F8(void* pool);
CgBounds* fn_800A22E0(void* pool);
void fn_800A66FC(void* matrix);
void fn_80112E94(void* list, void* node);
void fn_800FD04C(void* traversal, void* matrix);
void fn_801048C0(CgGraph* self, CgGroup* group);
void fn_8010498C(CgGraph* self, CgTraversal* ctx);
void fn_80104D24(CgGraph* self, CgTraversal* ctx);
igS32 fn_80104EB0(CgGraph* self, CgTraversal* ctx);
}

/* Flattens the group tree into _20. */
extern "C" void fn_801048C0(CgGraph* self, CgGroup* group) {
    igS32 n = group->_0C->_08;
    for (igS32 i = 0; i < n; i++) {
        void* child = group->_0C->_10[i];
        if (fn_8005A5AC(child, lbl_80239430))
            fn_801048C0(self, (CgGroup*)child);
        else
            cgAppend(self->_20, child);
    }
}

extern "C" void fn_8010498C(CgGraph* self, CgTraversal* ctx) {
    CgList* keep = ((CgSource*)ctx->_34)->_14;
    if (self->_34 == 0) {
        for (igS32 i = 0; i < self->_20->_08;) {
            if (keep->indexOf(self->_20->_10[i]) != -1)
                fn_800288A4(self->_20, i);
            else
                i++;
        }
        return;
    }
    if (self->_34 == 1) {
        for (igS32 i = self->_20->_08; i != 0;) {
            i--;
            if (keep->indexOf(self->_20->_10[i]) == -1)
                break;
            fn_800288A4(self->_20, self->_20->_08 - 1);
        }
    }
    igS32 count = self->_20->_08;
    for (igS32 i = 0; i < count; i++) {
        void* node = self->_20->_10[i];
        if (keep->indexOf(node) == -1)
            continue;
        cgAppend(self->_38, &self->_20->_10[i]);
        igU8 needCopy = 1;
        igS32 copies = self->_40->_08;
        if (lbl_80239530 == ((igObject*)node)->getMeta()) {
            for (igS32 j = 0; j < copies; j++) {
                void* copy = self->_40->_10[j];
                if (fn_8005A1C0(copy, node)) {
                    self->_20->put(i, copy);
                    cgAppend(self->_3C, copy);
                    needCopy = 0;
                    break;
                }
            }
        }
        if (needCopy) {
            igObject* copy = fn_8005A4DC(node, 0);
            self->_20->put(i, copy);
            cgAppend(self->_3C, copy);
            fn_8005B9F8(self->_40, copy);
            copy->release();
        }
    }
}

/* For every attribute entry, records each place it occurs in _20. */
extern "C" void fn_80104D24(CgGraph* self, CgTraversal* ctx) {
    igS32 n = ctx->_1D8->_08;
    for (igS32 i = 0; i < n; i++) {
        void* attr = ctx->_1D8->_10[i];
        igS32 found = self->_20->indexOf(attr);
        while (found != -1) {
            cgAppend(self->_24, (void*)i);
            cgAppend(self->_28, &self->_20->_10[found]);
            found = self->_20->indexFrom(attr, found + 1);
        }
    }
}

extern "C" igS32 fn_80104EB0(CgGraph* self, CgTraversal* ctx) {
    igS32 n = self->_20->_08;
    for (igS32 i = 0; i < n; i++) {
        CgSource* node = (CgSource*)self->_20->_10[i];
        if (fn_8005A5AC(node, lbl_802397C0)) {
            CgBinding* binding = fn_80106464(0);
            fn_8005B9F8(self->_30, binding);
            binding->release();
            CgArray* array = fn_80089950(0);
            if (array)
                array->addRef();
            if (binding->_08)
                binding->_08->release();
            binding->_08 = array;
            array->release();
            binding->_0C = &self->_20->_10[i];
            self->_20->put(i, array);
            igU32 count = node->_18->_08;
            array->setCount(count);
            for (igS32 k = 0; k < (igS32)count; k++) {
                igS32 index = ctx->_1E0->indexOf(node->_18->_10[k]);
                array->_10[k] = (void*)(index == -1 ? 0 : index);
            }
        } else if (fn_8005A5AC(node, lbl_80239330)) {
            CgBinding* binding = fn_80106464(0);
            fn_8005B9F8(self->_30, binding);
            binding->release();
            if (node)
                node->addRef();
            if (binding->_08)
                binding->_08->release();
            binding->_08 = node;
            binding->_0C = &self->_20->_10[i];
            self->_20->put(i, node);
        } else if (lbl_80239578 == node->getMeta()) {
            self->_20->put(i, self->_54);
        }
    }
    return 0;
}

extern "C" igS32 fn_80105208(CgGraph* self, void* arg) {
    if (self->_20->_08 > 0)
        ((CgVt*)self)->v070();

    CgTraversal* ctx = fn_80103CF0(0);
    ((igObjectVt*)ctx)->v0x064(arg);

    igObject* shared = fn_8005A4DC(ctx->_E8, 0);
    if (shared)
        shared->addRef();
    if (self->_54)
        self->_54->release();
    self->_54 = shared;
    self->_54->release();

    float matrix[16];
    fn_800A66FC(matrix);
    fn_800A66FC(matrix);

    CgList* roots = fn_801134F8(0);
    igS32 n = self->_1C ? self->_1C->_08 : 0;
    if (n == 0) {
        roots->release();
        ctx->release();
        return self->_50 = 1;
    }
    for (igS32 i = 0; i < n; i++)
        fn_80112E94(roots, self->_1C->_10[i]);
    fn_800FD04C(ctx, matrix);
    ((igObjectVt*)ctx)->v0x058(roots);
    CgGroup* result = (CgGroup*)((CgVt*)ctx)->v06C();
    roots->release();

    if (ctx->_1E4) {
        ctx->release();
        return self->_50 = 3;
    }
    fn_801048C0(self, result);
    if (self->_20->_08 == 0) {
        ctx->release();
        return self->_50 = 4;
    }

    igS32 count = ctx->_1D8->_08;
    for (igS32 i = 0; i < count; i++)
        fn_8005B9F8(self->_44, ctx->_1D8->_10[i]);
    count = ctx->_1DC->_08;
    for (igS32 i = 0; i < count; i++)
        fn_8005B9F8(self->_48, ctx->_1DC->_10[i]);
    self->_4C = ctx->_1E0->_08;

    if (lbl_80216F58 && ctx->_1E8 && !self->_0C) {
        CgBounds* bounds = fn_800A22E0(0);
        bounds->_08[0] = ((CgBounds*)ctx->_1E8)->_08[0];
        bounds->_08[1] = ((CgBounds*)ctx->_1E8)->_08[1];
        bounds->_08[2] = ((CgBounds*)ctx->_1E8)->_08[2];
        bounds->_14[0] = ((CgBounds*)ctx->_1E8)->_14[0];
        bounds->_14[1] = ((CgBounds*)ctx->_1E8)->_14[1];
        bounds->_14[2] = ((CgBounds*)ctx->_1E8)->_14[2];
        if (bounds)
            bounds->addRef();
        if (self->_0C)
            self->_0C->release();
        self->_0C = bounds;
        bounds->release();
    }

    count = ctx->_1F4->_08;
    for (igS32 i = 0; i < count; i++)
        fn_8005B9F8(self->_58, ctx->_1F4->_10[i]);

    fn_8010498C(self, ctx);
    fn_80104D24(self, ctx);
    igS32 code = fn_80104EB0(self, ctx);
    self->_50 = code;
    if (code) {
        ((CgVt*)self)->v070();
        self->_50 = code;
        ctx->release();
        return code;
    }
    ctx->release();
    return 0;
}
