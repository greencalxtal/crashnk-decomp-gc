//@ group: fn_1_23AE4C
//@ reference: fn_1_23AE4C
// 100 B, 3 copies. Tree lower_bound with a hidden return slot: the header
// sentinel is map+4, nodes have left at +0, right at +4 and key at +0xC. Walk
// down by key, remember the last node whose key is not below the target, then
// return it only when its key is >= the target, else the sentinel.
#include "rel/twins.h"

struct Eq23AE4CNode {
    Eq23AE4CNode* left;   // 0x00
    Eq23AE4CNode* right;  // 0x04
    u32 key;              // 0x08 (only +0xC is read)
    u32 kC;               // 0x0C
};

struct Eq23AE4CMap {
    u32 pad0;              // 0x00
    Eq23AE4CNode* root;    // 0x04
};

extern "C" void ${name}(Eq23AE4CNode** out, Eq23AE4CMap* map, u32* key) {
    Eq23AE4CNode* sentinel = (Eq23AE4CNode*)((char*)map + 4);
    Eq23AE4CNode* parent = sentinel;
    Eq23AE4CNode* n = map->root;
    u32 k = *key;
    while (n != 0) {
        if (n->kC < k) {
            n = n->right;
        } else {
            parent = n;
            n = n->left;
        }
    }
    if (parent == sentinel || k < parent->kC) {
        *out = sentinel;
    } else {
        *out = parent;
    }
}
