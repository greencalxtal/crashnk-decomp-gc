//@ group: fn_1_23ACB0
//@ reference: fn_1_23ACB0
// 196 B, 2 copies. Tree insert probe with a hidden return slot (node at +0,
// flag byte at +4): walk down by key keeping the parent and the last visited
// node (the sentinel starts at map+4); when there is no parent or its key is
// below the target, insert at the last node and report the first flag byte,
// otherwise report the parent with the second flag byte.
#include "rel/twins.h"

struct Eq23ACB0Node {
    Eq23ACB0Node* left;   // 0x00
    Eq23ACB0Node* right;  // 0x04
    u32 pad8;             // 0x08
    u32 key;              // 0x0C
};

struct Eq23ACB0Map {
    u32 pad0;                // 0x00
    Eq23ACB0Node* root;      // 0x04
};

struct Eq23ACB0Out {
    Eq23ACB0Node* node;   // 0x00
    u8 flag;              // 0x04
};

extern "C" {
extern Eq23ACB0Node* ${s1}(Eq23ACB0Map* map, Eq23ACB0Node* parent, int goLeft,
                        int leftmost, u32* key);
extern u8 ${s2};
extern u8 ${s3};
}

extern "C" void ${name}(Eq23ACB0Out* out, Eq23ACB0Map* map, u32* key) {
    Eq23ACB0Node* n = map->root;
    Eq23ACB0Node* parent = 0;
    Eq23ACB0Node* last = (Eq23ACB0Node*)((char*)map + 4);
    u32 k = *key;
    int goLeft = 1;
    int leftmost = 1;
    while (n != 0) {
        last = n;
        if (k < n->key) {
            n = n->left;
            goLeft = 1;
        } else {
            parent = n;
            n = n->right;
            goLeft = 0;
            leftmost = 0;
        }
    }
    if (parent == 0 || parent->key < *key) {
        out->node = ${s1}(map, last, goLeft, leftmost, key);
        out->flag = ${s2};
    } else {
        out->node = parent;
        out->flag = ${s3};
    }
}
