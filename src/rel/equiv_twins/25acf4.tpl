//@ group: fn_1_25ACF4
//@ reference: fn_1_25ACF4
// 176 B, 2 copies. Ordered-tree lookup/insert helper: walk from the root
// (tree+4) comparing the unsigned key at node+0xC, remembering the last node
// and the parent reached by a right turn; an equal-or-smaller parent key
// returns the node's own +0xC slot, otherwise the pair {key, global} is handed
// to the insert helper together with the last node and the two flags mwcc
// keeps in r5/r6 (left turn taken, no right turn taken) and the returned node's
// +0xC slot is returned. The empty tree passes &root as the "node", so the
// helper's left store fills the root itself.
#include "rel/twins.h"

struct Eq25ACF4Node {
    Eq25ACF4Node* left;    // 0x00
    Eq25ACF4Node* right;   // 0x04
    u8 pad8[4];            // 0x08
    u32 key;               // 0x0C
};

struct Eq25ACF4Tree {
    u8 pad0[4];            // 0x00
    Eq25ACF4Node* root;    // 0x04
};

extern "C" {
extern u32 ${s1}[];
extern void* ${s2}(void* tree, void* node, int left, int allLeft, u32* pair);
}

extern "C" u32* ${name}(Eq25ACF4Tree* tree, u32* key) {
    u32 k = *key;
    Eq25ACF4Node* cur = tree->root;
    Eq25ACF4Node* parent = 0;
    Eq25ACF4Node* last = (Eq25ACF4Node*)((u8*)tree + 4);
    int left = 1;
    int allLeft = 1;
    while (cur) {
        last = cur;
        if (k < cur->key) {
            cur = cur->left;
            left = 1;
        } else {
            parent = cur;
            cur = cur->right;
            left = 0;
            allLeft = 0;
        }
    }
    if (parent && parent->key >= *key)
        return &parent->key;
    u32 pair[2];
    pair[0] = *key;
    pair[1] = ${s1}[0];
    return (u32*)((u8*)${s2}(tree, last, left, allLeft, pair) + 0xC);
}
