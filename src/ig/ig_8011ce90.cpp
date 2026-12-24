// ig unit .text 0x8011CE90-0x8011D09C (2 functions): finds a node by name and
// meta class in a tree, and moves a node out of its parents into another one.

#include "ig/ig_object.h"

#pragma auto_inline off

extern "C" igU8 fn_8005A5AC(void* obj, void* meta);
extern "C" int strcmp(const char* a, const char* b);
extern "C" void* lbl_802408D8; /* meta class of the nodes with children */
extern "C" void fn_8011318C(void* a, void* b);
extern "C" void fn_80112E94(void* a, void* b);

struct NodeList : igContainer {
    void** _10;
    igS32 indexOf(void* value) {
        for (igS32 i = 0; i < _08; i++) {
            if (_10[i] == value)
                return i;
        }
        return -1;
    }
};

struct TreeNode : igObject {
    virtual igS32 parentCount();       /* 0x50 */
    virtual TreeNode* parent(igS32 i); /* 0x54 */
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80(igS32 index, TreeNode* node); /* 0x80 */
    const char* name;                              /* 0x08 */
    igU8 _0C[0x1C - 0x0C];
    NodeList* children;                            /* 0x1C */
};

extern "C" TreeNode* fn_8011CE90(TreeNode* node, const char* name, void* meta) {
    if (fn_8005A5AC(node, meta) && node->name && strcmp(node->name, name) == 0)
        return node;
    if (fn_8005A5AC(node, lbl_802408D8)) {
        igU32 count = node->children ? node->children->_08 : 0;
        for (igU32 i = 0; i < count; i++) {
            TreeNode* found = fn_8011CE90((TreeNode*)node->children->_10[i], name, meta);
            if (found)
                return found;
        }
    }
    return 0;
}

extern "C" void fn_8011CF74(TreeNode* self, TreeNode* node) {
    igRef<TreeNode> keep(self);
    for (igS32 i = self->parentCount() - 1; i >= 0; i--) {
        TreeNode* p = self->parent(i);
        p->v80(p->children->indexOf(self), node);
        fn_8011318C(p, self);
    }
    fn_80112E94(node, self);
}
