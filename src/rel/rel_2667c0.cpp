// main_rel unit .text 0x2667C0-0x266C00
// Template instances of the Havok BV data cache: map<Key, ...>::find and
// vector<u16>::insert(pos, n, value).
#include "global.h"
#include "string.h"

struct Key2667 {
    u32 k0;
    u32 k1;
    u32 k2;
};

static inline bool keyLess(const Key2667& a, const Key2667& b) {
    return a.k1 != b.k1 ? a.k1 < b.k1 : (a.k2 != b.k2 ? a.k2 < b.k2 : a.k0 < b.k0);
}

struct Node2667 {
    Node2667* left;
    Node2667* right;
    u32 pad8;
    Key2667 key; // 0x0C
};

struct Map2667 {
    u32 pad0;
    Node2667* root; // 0x04: the word at +4 is also the end node
};

extern "C" void fn_1_2667C0(Node2667** out, Map2667* map, Key2667* key) {
    Node2667* end = (Node2667*)((u8*)map + 4);
    Node2667* parent = end;
    Node2667* n = map->root;
    while (n != 0) {
        if (!keyLess(n->key, *key)) {
            parent = n;
            n = n->left;
        } else {
            n = n->right;
        }
    }
    if (parent == end || keyLess(*key, parent->key)) {
        *out = (Node2667*)((u8*)map + 4);
    } else {
        *out = parent;
    }
}

struct Vec2667 {
    u32 capacity; // 0x00
    u32 size;     // 0x04
    u16* data;    // 0x08
};

struct Guard2667 {
    void* vtable;
    char* message;
};

extern "C" {
extern char lbl_1_data_35578;
extern char lbl_1_data_35568;
extern char lbl_1_data_35558;
extern char lbl_1_rodata_1A808;
extern char lbl_1_rodata_1A824;
void* fn_80006D70(u32 size);
void fn_1_258AA8(char** str, void* buf);
void fn_1_2588C4(void*);
void fn_800081C4(char* type, Guard2667* object, void (*dtor)(void*));
void* fn_1_236CD0(u32 size, int align);
void fn_1_236D24(void* p);
}

// std::fill_n as retail unrolled it; value is re-read for every element.
static inline void fill(u16* out, const u16* value, u32 n) {
    for (u32 blocks = n >> 3; blocks != 0; --blocks) {
        out[0] = *value;
        out[1] = *value;
        out[2] = *value;
        out[3] = *value;
        out[4] = *value;
        out[5] = *value;
        out[6] = *value;
        out[7] = *value;
        out += 8;
    }
    for (n &= 7; n != 0; --n) {
        *out++ = *value;
    }
}

extern "C" void fn_1_2668D4(Vec2667* v, u16* pos, u32 n, u16* value) {
    if (n == 0) {
        return;
    }
    if (n > 0x7FFFFFFF || v->size > 0x7FFFFFFF - n) {
        Guard2667 g;
        g.vtable = &lbl_1_data_35578;
        g.vtable = &lbl_1_data_35568;
        char* buf = (char*)fn_80006D70(strlen(&lbl_1_rodata_1A808) + 1);
        fn_1_258AA8(&g.message, buf);
        strcpy(g.message, &lbl_1_rodata_1A808);
        g.vtable = &lbl_1_data_35558;
        fn_800081C4(&lbl_1_rodata_1A824, &g, fn_1_2588C4);
    }
    u32 newSize = v->size + n;
    u32 capacity = v->capacity;
    if (newSize <= capacity) {
        u16* end = v->data + v->size;
        u16* source = value;
        u32 after = end - pos;
        // value inside the moved tail moves with it (retail bounds kept)
        if (end - (after - n) <= value && value < end) {
            source = value + n;
        }
        if (after != 0) {
            memmove(end + n - after, pos, after * 2);
        }
        fill(pos, source, n);
        v->size += n;
    } else {
        u16* old = v->data;
        s32 index = pos - old;
        u32 newCapacity = capacity != 0 ? capacity : 1;
        while (newSize > newCapacity) {
            if (newCapacity < 0x3FFFFFFF) {
                newCapacity *= 2;
            } else {
                newCapacity = 0x7FFFFFFF;
            }
        }
        v->data = (u16*)fn_1_236CD0(newCapacity * 2, 0xE);
        u16* out = v->data + index;
        fill(out, value, n);
        if (old != 0) {
            memcpy(v->data, old, index * 2);
            u16* tail = old + index;
            memcpy(v->data + index + n, tail, (old + v->size - tail) * 2);
            fn_1_236D24(old);
        }
        v->size = newSize;
        v->capacity = newCapacity;
    }
}
