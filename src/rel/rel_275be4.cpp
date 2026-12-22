// REL unit .text 0x275BE4..0x275CE0 (inside auto/tu_275b84): ordered-map
// insert by a signed 64-bit key. Walks the tree at map+4 comparing the node key
// at +0x10 and keeps the last node not above the key; when it holds the key it
// is reported (flag lbl_1_data_362DD), otherwise fn_1_2781A8 inserts at the last
// node visited (flag lbl_1_data_362DC).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed long long s64;

struct Node {
    Node* left;   // 0x0
    Node* right;  // 0x4
    u32 pad[2];   // 0x8
    s64 key;      // 0x10
};
struct Tree {
    u32 pad0;     // 0x0
    Node* root;   // 0x4
};

extern "C" {
extern char lbl_1_data_362DC;
extern char lbl_1_data_362DD;
void* fn_1_2781A8(void* map, void* parent, bool left, bool leftmost, void* key);
}

extern "C" void fn_1_275BE4(char* out, Tree* map, s64* key) {
    bool left = true;
    bool leftmost = true;
    Node* node = map->root;
    Node* last = (Node*)&map->root;
    Node* below = 0;
    while (node != 0) {
        last = node;
        if (*key < node->key) {
            node = node->left;
            left = true;
        } else {
            below = node;
            node = node->right;
            left = false;
            leftmost = false;
        }
    }
    if (below == 0 || below->key < *key) {
        *(void**)out = fn_1_2781A8(map, last, left, leftmost, key);
        out[4] = lbl_1_data_362DC;
    } else {
        *(Node**)out = below;
        out[4] = lbl_1_data_362DD;
    }
}
