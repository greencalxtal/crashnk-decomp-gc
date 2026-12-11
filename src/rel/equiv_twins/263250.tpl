//@ group: fn_1_263250
//@ reference: fn_1_263250
// 156 B, 2 copies. Tree lower_bound with a 64-bit key (high word at +0x10,
// low at +0x14) and a hidden return slot; the header sentinel is map+4.
#include "rel/twins.h"

typedef unsigned long long u64;

struct Eq263250Node {
    Eq263250Node* left;   // 0x00
    Eq263250Node* right;  // 0x04
    u32 pad8;             // 0x08
    u32 padC;             // 0x0C
    u32 keyHi;            // 0x10
    u32 keyLo;            // 0x14
};

struct Eq263250Map {
    u32 pad0;              // 0x00
    Eq263250Node* root;    // 0x04
};

extern "C" void ${name}(Eq263250Node** out, Eq263250Map* map, u32* key) {
    Eq263250Node* sentinel = (Eq263250Node*)((char*)map + 4);
    Eq263250Node* parent = sentinel;
    Eq263250Node* n = map->root;
    u32 kHi = key[0];
    u32 kLo = key[1];
    while (n != 0) {
        u64 nk = ((u64)n->keyHi << 32) | n->keyLo;
        u64 k = ((u64)kHi << 32) | kLo;
        if (nk < k) {
            n = n->right;
        } else {
            parent = n;
            n = n->left;
        }
    }
    if (parent == sentinel) {
        *out = sentinel;
        return;
    }
    u64 pk = ((u64)parent->keyHi << 32) | parent->keyLo;
    u64 k = ((u64)kHi << 32) | kLo;
    if (k < pk) {
        *out = sentinel;
    } else {
        *out = parent;
    }
}
