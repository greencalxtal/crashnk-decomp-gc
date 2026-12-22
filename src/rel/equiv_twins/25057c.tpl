//@ group: fn_1_25057C
//@ reference: fn_1_25057C
// 268 B, 2 copies. Ordered-tree lookup returning a (node, byte) pair: walks
// the tree at tree+4 keeping the last node visited when the key was not less
// (the maximum node <= key) and the last node visited. If there is no such node
// or its key is below the searched key, ${s1} inserts at the last node (left
// and leftmost flags) and the pair is (new node, ${s2}); otherwise the key
// exists and the pair is (node, ${s3}).
#include "rel/twins.h"

struct Eq25057CKey {
    u32 f0;             // 0x00
    u32 f4;             // 0x04
};

struct Eq25057CNode {
    Eq25057CNode* f0;   // 0x00 left
    Eq25057CNode* f4;   // 0x04 right
    u8 pad8[4];
    Eq25057CKey key;    // 0x0C
};

struct Eq25057CTree {
    u32 f0;             // 0x00
    Eq25057CNode* f4;   // 0x04 root
};

struct Eq25057COut {
    void* f0;           // 0x00
    u8 f4;              // 0x04
};

extern "C" {
extern void* ${s1}(void* tree, void* parent, bool left, bool leftmost, void* key);
extern u8 ${s2};
extern u8 ${s3};
}

static inline bool keyLess(const Eq25057CKey* a, const Eq25057CKey* b) {
    bool less = false;
    if (a->f0 < b->f0 || (a->f0 == b->f0 && a->f4 < b->f4)) {
        less = true;
    }
    return less;
}

extern "C" void ${name}(Eq25057COut* out, Eq25057CTree* tree, Eq25057CKey* key) {
    bool left = true;
    bool leftmost = true;
    Eq25057CNode* cur = tree->f4;
    Eq25057CNode* last = (Eq25057CNode*)&tree->f4;
    Eq25057CNode* below = 0;
    while (cur != 0) {
        last = cur;
        if (keyLess(key, &cur->key)) {
            cur = cur->f0;
            left = true;
        } else {
            below = cur;
            cur = cur->f4;
            left = false;
            leftmost = false;
        }
    }
    if (below == 0 || keyLess(&below->key, key)) {
        out->f0 = ${s1}(tree, last, left, leftmost, key);
        out->f4 = ${s2};
    } else {
        out->f0 = below;
        out->f4 = ${s3};
    }
}
