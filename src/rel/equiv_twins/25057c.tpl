//@ group: fn_1_25057C
//@ reference: fn_1_25057C
// 268 B, 2 copies. Ordered-tree lookup returning a (node, byte) pair: walks
// the tree at tree+4 keeping the last node visited when the key was not less
// (the maximum node <= key) and its parent. If that node is null the pair is
// (null, ${s2}); if its key is below the searched key it is also (node,
// ${s2}); otherwise ${s3}(tree, parent) is called and its result stored with
// ${s1}. Every branch and store traced from the asm.
#include "rel/twins.h"

struct Eq25057CNode {
    Eq25057CNode* f0;   // 0x00 left
    Eq25057CNode* f4;   // 0x04 right
    u8 pad8[4];
    u32 fC;             // 0x0C key0
    u32 f10;            // 0x10 key1
};

struct Eq25057CTree {
    u32 f0;             // 0x00
    Eq25057CNode* f4;   // 0x04 root
};

struct Eq25057CKey {
    u32 f0;             // 0x00
    u32 f4;             // 0x04
};

struct Eq25057COut {
    void* f0;           // 0x00
    u8 f4;              // 0x04
};

extern "C" {
extern void* ${s1}(void* tree, void* parent, int goLeft, int leftmost,
                Eq25057CKey* key);
extern u8 ${s2};
extern u8 ${s3};
}

extern "C" void ${name}(Eq25057COut* out, Eq25057CTree* tree, Eq25057CKey* key) {
    u32 k0 = key->f0;
    u32 k1 = key->f4;
    Eq25057CNode* cur = tree->f4;
    Eq25057CNode* y = 0;
    Eq25057CNode* parent = (Eq25057CNode*)((char*)tree + 4);
    int goLeft = 1;
    int leftmost = 1;
    while (cur != 0) {
        parent = cur;
        if (k0 < cur->fC || (k0 == cur->fC && k1 < cur->f10)) {
            cur = cur->f0;
            goLeft = 1;
        } else {
            y = cur;
            cur = cur->f4;
            goLeft = 0;
            leftmost = 0;
        }
    }
    if (y == 0 || y->fC < key->f0 || (y->fC == key->f0 && y->f10 < key->f4)) {
        out->f0 = ${s1}(tree, parent, goLeft, leftmost, key);
        out->f4 = ${s2};
    } else {
        out->f0 = y;
        out->f4 = ${s3};
    }
}
