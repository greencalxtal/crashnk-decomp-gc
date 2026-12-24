// ig unit .text 0x80103300-0x801035FC: visitors of the graph compile
// traversal. Each returns 2 (stop) when the walk of the node's children did.
#include "ig/ig_compile_graph.h"

struct CgNode : public igObject {
    igU8 _08[0x20 - 0x08];
    CgList* _20;
    igU8 _24[4];
    CgList* _28;
};

/* The object made by fn_8010361C. */
struct CgEntry : public igObject {
    CgList* _08;
};

extern "C" {
igObject* fn_80093924(void* pool);
CgEntry* fn_8010361C(void* pool);
CgArray* fn_80089950(void* pool);
void fn_800F77D4(void* stack, void* elem);
void fn_800F787C(void* stack, void* elem);
igS32 fn_801362B8(void* self, void* node);
igS32 fn_800FEF38(void* self, void* node);
}

extern "C" igS32 fn_80103300(CgTraversal* self, void* obj) {
    fn_8005B9F8(self->_1F4, obj);
    ((igObjectVt*)obj)->v0x0A4(self);
    return 0;
}

extern "C" igS32 fn_80103358(CgTraversal* self, CgNode* node) {
    void* stack = self->_34;
    self->_1F0 = 1;
    igObject* attr = fn_80093924(0);
    CgEntry* entry = fn_8010361C(0);
    entry->_08 = node->_20;
    fn_8005B9F8(self->_1D8, attr);
    fn_8005B9F8(self->_1DC, entry);
    attr->release();
    entry->release();
    fn_800F77D4(stack, attr);
    igS32 result = fn_801362B8(self, node);
    fn_800F787C(stack, attr);
    if (result == 2)
        return 2;
    return 0;
}

extern "C" igS32 fn_8010344C(CgTraversal* self, CgNode* node) {
    void* stack = self->_34;
    self->_1F0 = 1;
    CgArray* array = fn_80089950(0);
    fn_8005B9F8(self->_1F8, array);
    array->release();
    array->setCount(node->_28->_08);
    for (igS32 i = 0; i < node->_28->_08; i++)
        array->_10[i] = node->_28->_10[i];
    fn_800F77D4(stack, array);
    igS32 result = fn_800FEF38(self, node);
    fn_800F787C(stack, array);
    if (result == 2)
        return 2;
    return 0;
}

extern "C" igS32 fn_80103584(void* self, CgNode* node) {
    CgList* children = node->_20;
    if (children->_08 > 0)
        ((igObjectVt*)node)->v0x070(children);
    if (fn_801362B8(self, node) == 2)
        return 2;
    return 0;
}
