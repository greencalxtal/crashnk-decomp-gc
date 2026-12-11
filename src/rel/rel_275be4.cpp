// REL unit .text 0x275BE4..0x275CE0 (inside auto/tu_275b84): ordered-map
// insert position by a signed 64-bit key. Walks the tree at map+4 comparing
// the node key at +0x10, keeps the last node not greater than the key, and
// reports it when it holds the key (flag lbl_1_data_362DD); otherwise it
// inserts through fn_1_2781A8(map, parent, goLeft, leftmost, key) (flag
// lbl_1_data_362DC).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned int u32;
typedef long long s64;

struct Node {
    Node* left;   // 0x0
    Node* right;  // 0x4
    u32 pad[2];   // 0x8
    s64 key;      // 0x10
};

extern "C" {
extern char lbl_1_data_362DC;
extern char lbl_1_data_362DD;
void* fn_1_2781A8(void* map, void* parent, int goLeft, int leftmost, s64* key);
}

extern "C" void fn_1_275BE4(char* out, char* map, s64* key) {
    Node* node = *(Node**)(map + 4);
    Node* found = 0;
    Node* last = (Node*)(map + 4);
    s64 k = *key;
    int goLeft = 1;
    int leftmost = 1;
    while (node != 0) {
        last = node;
        if (k < node->key) {
            node = node->left;
            goLeft = 1;
        } else {
            found = node;
            node = node->right;
            goLeft = 0;
            leftmost = 0;
        }
    }
    if (found == 0 || found->key < *key) {
        *(void**)out = fn_1_2781A8(map, last, goLeft, leftmost, key);
        out[4] = lbl_1_data_362DC;
    } else {
        *(Node**)out = found;
        out[4] = lbl_1_data_362DD;
    }
}
