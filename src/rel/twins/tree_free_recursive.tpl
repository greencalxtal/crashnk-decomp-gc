//@ reference: fn_1_25AED4
// Frees a binary tree: both children recursively through ${s1} (the same root
// pointer is passed along), then the node through ${s2}. `auto_inline off`
// stops mwcc from unrolling the recursion; retail does not (6 more copies).
#include "rel/twins.h"
#pragma auto_inline off
struct TwinTreeFreeNode {
    TwinTreeFreeNode* left;     // 0x00
    TwinTreeFreeNode* right;    // 0x04
};
extern "C" void ${s1}(void* self, TwinTreeFreeNode* node);
extern "C" void ${s2}(TwinTreeFreeNode* node);
extern "C" void ${name}(void* self, TwinTreeFreeNode* node) {
    if (node->left) {
        ${s1}(self, node->left);
    }
    if (node->right) {
        ${s1}(self, node->right);
    }
    ${s2}(node);
}
