// REL unit .text 0x1F9964..0x1FA2B4 (card 764).
//
// EQUIVALENT, not matching (see docs/EQUIVALENT.md).
//
// Owner layout (offsets from retail): +0x2C running element total (the sum of
// node counts), +0x30 entry count and +0x34 entry array (0x20-byte entries of
// eight floats), +0x38 node list, +0x4C word, +0x50 array of 16-byte records
// sized by +0x2C, +0x54 flag byte. A node is a refcounted record: +4 refcount,
// +8 element count, +0xC element array of 0x34-byte elements. Names are local
// placeholders: only offsets, call targets and the search/append protocol are
// verified from retail.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern "C" {
void fn_1_1F8C4C(void* self);
void fn_800590E4(void* p);
void* fn_8005A648(void* self, u32 size);
void* fn_8005A728(void* self, void* old, u32 bytes);
void* fn_8005A8B4(void* self);
void fn_8005B9F8(void* list, void* value);
void* fn_1_1F7BE4(void* obj);
s32 fn_1_1F8FD8(void* batch, void* scene, void* source);
s32 fn_1_1F96FC(void* arg0, void* arg1, void* arg2);
extern void* lbl_1_bss_5A1E4;
extern const f32 lbl_1_rodata_174D0;
extern const f32 lbl_1_rodata_174D8;
extern const f32 lbl_1_rodata_174DC;
}

struct Entry {
    f32 v[8];  // 0x00..0x1C
};

// one element of a node's array, 0x34 bytes
struct Elem {
    s32 f00;
    s32 f04;
    s32 f08;
    f32 f0C, f10, f14;
    f32 f18, f1C;
    f32 f20, f24, f28, f2C;
    u32 f30;
};

struct Node {
    u8 pad00[4];
    s32 refs;     // 0x04
    s32 count;    // 0x08
    Elem* elems;  // 0x0C
};

struct List {
    u8 pad00[8];
    s32 count;     // 0x08
    u8 pad0C[4];
    Node** nodes;  // 0x10
};

struct Owner {
    u8 pad00[0x2C];
    s32 f2C;      // 0x2C
    s32 f30;      // 0x30
    Entry* f34;   // 0x34
    List* f38;    // 0x38
    u8 pad3C[0x10];
    s32 f4C;      // 0x4C
    void* f50;    // 0x50
    u8 f54;       // 0x54
};

static bool sameEntry(const Entry* a, const Entry* b) {
    for (s32 k = 0; k < 8; k++) {
        if (a->v[k] != b->v[k]) {
            return false;
        }
    }
    return true;
}

// index of the first entry equal to key, or f30 when there is none
static s32 findEntry(Owner* self, const Entry* key) {
    for (s32 j = 0; j < self->f30; j++) {
        if (sameEntry(&self->f34[j], key)) {
            return j;
        }
    }
    return self->f30;
}

extern "C" s32 fn_1_1F9964(Owner* self, const Entry* key) {
    s32 found = findEntry(self, key);
    if (found != self->f30) {
        return found;
    }
    s32 n = self->f30;
    self->f30 = n + 1;
    self->f34 = (Entry*)fn_8005A728(self, self->f34, (u32)(n + 1) * 0x20);
    self->f34[n] = *key;
    return n;
}

// For each of the n input entries, writes its index into out[] (existing or
// appended). Entries not yet in the table are appended once, in input order.
extern "C" s32 fn_1_1F9B34(Owner* self, s32 n, Entry* src, s32* out) {
    s32 fresh = 0;
    for (s32 i = 0; i < n; i++) {
        s32 j = findEntry(self, &src[i]);
        if (j != self->f30) {
            out[i] = j;
            continue;
        }
        // first occurrence of a value that is not in the table yet
        s32 k = i + 1;
        while (k < n && !sameEntry(&src[i], &src[k])) {
            k++;
        }
        if (k == n) {
            fresh++;
        }
    }
    if (fresh == 0) {
        return 1;
    }
    self->f34 = (Entry*)fn_8005A728(self, self->f34, (u32)(self->f30 + fresh) * 0x20);
    for (s32 i = 0; i < n; i++) {
        s32 j = findEntry(self, &src[i]);
        if (j == self->f30) {
            self->f34[j] = src[i];
            self->f30 = j + 1;
        }
        out[i] = j;
    }
    return 1;
}

extern "C" Elem* fn_1_1F9FBC(Owner* self, s32 n) {
    if (n == 0) {
        return 0;
    }
    self->f2C += n;
    Node* node = (Node*)fn_1_1F7BE4(fn_8005A8B4(self));
    fn_8005B9F8(self->f38, node);
    node->count = n;
    Elem* elems = (Elem*)fn_8005A648(self, (u32)n * 0x34);
    node->elems = elems;
    for (s32 i = 0; i < n; i++) {
        Elem* e = &elems[i];
        e->f00 = 0;
        e->f04 = 0;
        e->f08 = 0;
        e->f0C = lbl_1_rodata_174D0;
        e->f10 = lbl_1_rodata_174D0;
        e->f14 = lbl_1_rodata_174D0;
        e->f18 = lbl_1_rodata_174D8;
        e->f1C = lbl_1_rodata_174D8;
        e->f20 = lbl_1_rodata_174D0;
        e->f24 = lbl_1_rodata_174DC;
        e->f28 = lbl_1_rodata_174D0;
        e->f2C = lbl_1_rodata_174D0;
        e->f30 = 0x00FFFFFF;
    }
    self->f50 = fn_8005A728(self, self->f50, (u32)self->f2C << 4);
    fn_1_1F8C4C(self);
    if (node != 0) {
        node->refs -= 1;
        if ((node->refs & 0x7FFFFF) == 0) {
            fn_800590E4(node);
        }
    }
    return elems;
}

// Global element index of the element at key (-1 if key is not on an element
// boundary of any node).
extern "C" s32 fn_1_1FA114(Owner* self, u8* key) {
    List* list = self->f38;
    s32 base = 0;
    for (s32 i = 0; i < list->count; i++) {
        Node* node = list->nodes[i];
        u8* first = (u8*)node->elems;
        u8* last = first + (node->count - 1) * 0x34;
        if (key >= first && key <= last) {
            u32 off = (u32)(key - first);
            if (off % 0x34 != 0) {
                return -1;
            }
            return base + (s32)(off / 0x34);
        }
        base += node->count;
    }
    return -1;
}

// Element at global index `index`, or 0 when out of range.
extern "C" void* fn_1_1FA1A0(Owner* self, u32 index) {
    List* list = self->f38;
    s32 i = 0;
    while (i < list->count) {
        Node* node = list->nodes[i];
        if (index < (u32)node->count) {
            return (u8*)node->elems + index * 0x34;
        }
        index -= (u32)node->count;
        i++;
    }
    return 0;
}

extern "C" void fn_1_1FA1F4(Owner* self) {
    if ((u32)self->f2C == 0 || (u32)self->f30 == 0) {
        self->f54 = 0;
        return;
    }
    self->f54 = 1;
    self->f4C = 0;
}

extern "C" void fn_1_1FA22C(Owner* self, void* a, void* b) {
    if (self->f54 == 0) {
        return;
    }
    if (b == 0) {
        b = lbl_1_bss_5A1E4;
    }
    self->f54 = 0;
    if ((u32)self->f4C != 0) {
        fn_1_1F8FD8(self, a, b);
        fn_1_1F96FC(self, a, b);
    }
}
