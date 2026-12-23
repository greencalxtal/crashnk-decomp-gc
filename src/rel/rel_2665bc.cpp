// main_rel unit .text 0x2665BC-0x26675C
// Tree map helpers of the Havok BV data cache.
#include "global.h"

struct Tree2665 {
    void* root;
};

extern "C" {
void fn_1_266ED0(Tree2665* self, void* node);
void* fn_1_266F5C(Tree2665* self, void* a, void* b, void* parent);
}

extern "C" void fn_1_2665BC(Tree2665* self, void* a, void* b) {
    if (self->root != 0) {
        fn_1_266ED0(self, self->root);
    }
    self->root = fn_1_266F5C(self, a, b, 0);
}

struct Ref2665 {
    void* node;
};

extern "C" {
void fn_1_2667C0(void** out, void* map, void* key);
void fn_1_267A20(void* map, Ref2665* ref);
}

extern "C" u32 fn_1_266624(void* map, void* key) {
    void* it;
    fn_1_2667C0(&it, map, key);
    if (it == (u8*)map + 4) {
        return 0;
    }
    Ref2665 ref;
    ref.node = it;
    fn_1_267A20(map, &ref);
    return 1;
}

struct Pair2665 {
    u32 key;
    u32 value[10];
};

struct Node2665 {
    Node2665* left;
    Node2665* right;
    u32 pad8;
    Pair2665 pair; // 0x0C
};

struct Map2665 {
    u32 pad0;
    Node2665* root; // 0x04: the word at +4 is also the end node
};

extern "C" Node2665* fn_1_267888(Map2665* map, Node2665* parent, int isLeft, int isLeftmost,
                                 Pair2665* pair);

// map[key]: find the entry, inserting a zeroed one when it is missing.
extern "C" Pair2665* fn_1_26668C(Map2665* map, u32* key) {
    Node2665* parent = (Node2665*)((u8*)map + 4);
    Node2665* floor = 0;
    int isLeft = 1;
    int isLeftmost = 1;
    Node2665* n = map->root;
    u32 k = *key;
    while (n != 0) {
        if (k < n->pair.key) {
            parent = n;
            n = n->left;
            isLeft = 1;
        } else {
            floor = n;
            n = n->right;
            isLeft = 0;
            isLeftmost = 0;
        }
    }
    if (floor == 0 || floor->pair.key < *key) {
        Pair2665 pair;
        pair.value[0] = 0;
        pair.value[1] = 0;
        pair.value[2] = 0;
        pair.value[3] = 0;
        pair.value[4] = 0;
        pair.value[5] = 0;
        pair.value[6] = 0;
        pair.value[7] = 0;
        pair.value[8] = 0;
        pair.value[9] = 0;
        pair.key = *key;
        return &fn_1_267888(map, parent, isLeft, isLeftmost, &pair)->pair;
    }
    return &floor->pair;
}
