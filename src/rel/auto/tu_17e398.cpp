// REL unit .text 0x17E398..0x17E5E0 (fn_1_17E398).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// VV effect entry update. When the entry's +0x108 flag is clear it either
// copies the 4x4 matrix at +0xC of the object selected from the global node
// graph into the entry's +0x118 payload (when +0x158 is set), or resets it to
// identity, then stamps the entry's +0xE0 key with the running 64-bit value
// lbl_1_bss_49D50. When +0x108 is set it adds the entry's +0x64 translation to
// the running position lbl_1_bss_49DB8, dispatches through fn_1_184BC8 with
// the entry's +0x1C manager, and pops the position again. Returns 0 on the
// first path and fn_1_184BC8's result on the second.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned long long u64;
typedef signed int s32;
typedef float f32;

struct M44 {
    f32 m[16];
};

// The node graph entry: count at +8, pointer array at +0x10, fallback at
// +0x14, current index at +0x18.
struct Node {
    u8 pad00[0x8];
    s32 count;       // 0x08
    u8 pad0C[0x4];
    void** items;    // 0x10
    void* fallback;  // 0x14
    s32 index;       // 0x18
};

struct Meta {
    u8 pad00[0x8];
    s32 slot;  // 0x08
};

struct Arr10 {
    u8 pad00[0x10];
    void** items;  // 0x10
};

struct B34 {
    u8 pad00[0x10];
    Arr10* f10;  // 0x10
    u8 pad14[0x30];
    s32* f44;  // 0x44
};

struct Arg {
    u8 pad00[0x34];
    B34* f34;  // 0x34
};

// The selected graph object: a 4x4 matrix at +0xC.
struct Elem {
    u8 pad00[0xC];
    M44 mat;  // 0x0C
};

// The VV effect entry.
struct Entry {
    u8 pad00[0x1C];
    void* f1C;  // 0x1C
    u8 pad20[0x44];
    M44 f64;  // 0x64
    u8 padA4[0x3C];
    u64 fE0;  // 0xE0
    u8 padE8[0x20];
    u8 f108;  // 0x108
    u8 pad109[0xF];
    M44 f118;  // 0x118
    u8 f158;   // 0x158
};

extern "C" {
extern void* lbl_80239590;
extern u64 lbl_1_bss_49D50;
extern f32 lbl_1_bss_49DB8[3];
void fn_800A66FC(M44* m);
void fn_800A6EFC(M44* m, f32* t);
s32 fn_1_184BC8(void* a, Arg* b, Entry* c);
}

// Element lookup of a node: the current index when set, else the last item,
// else the fallback.
static inline void* node_get(Node* n) {
    if (n->index >= 0) {
        return n->items[n->index];
    }
    s32 count = n->count;
    if (count != 0) {
        s32 i = count - 1;
        return n->items[i];
    }
    return n->fallback;
}

// The object selected by the graph's slot table for the current meta index.
static inline Elem* graph_get(B34* b) {
    s32 slot = ((Meta*)lbl_80239590)->slot;
    return (Elem*)node_get((Node*)b->f10->items[b->f44[slot]]);
}

extern "C" s32 fn_1_17E398(Entry* self, Arg* arg) {
    if (self->f108 == 0) {
        if (self->f158 != 0) {
            // Retail tests the address of the matrix field, elem + 0xC.
            Elem* e = graph_get(arg->f34);
            if (&e->mat != 0) {
                Elem* e2 = graph_get(arg->f34);
                self->f118.m[0] = e2->mat.m[0];
                self->f118.m[1] = e2->mat.m[1];
                self->f118.m[2] = e2->mat.m[2];
                self->f118.m[3] = e2->mat.m[3];
                self->f118.m[4] = e2->mat.m[4];
                self->f118.m[5] = e2->mat.m[5];
                self->f118.m[6] = e2->mat.m[6];
                self->f118.m[7] = e2->mat.m[7];
                self->f118.m[8] = e2->mat.m[8];
                self->f118.m[9] = e2->mat.m[9];
                self->f118.m[10] = e2->mat.m[10];
                self->f118.m[11] = e2->mat.m[11];
                self->f118.m[12] = e2->mat.m[12];
                self->f118.m[13] = e2->mat.m[13];
                self->f118.m[14] = e2->mat.m[14];
                self->f118.m[15] = e2->mat.m[15];
            } else {
                fn_800A66FC(&self->f118);
            }
        }
        self->fE0 = lbl_1_bss_49D50;
        return 0;
    }
    f32 v[3];
    fn_800A6EFC(&self->f64, v);
    lbl_1_bss_49DB8[0] += v[0];
    lbl_1_bss_49DB8[1] += v[1];
    lbl_1_bss_49DB8[2] += v[2];
    s32 ret = fn_1_184BC8(self->f1C, arg, self);
    lbl_1_bss_49DB8[0] -= v[0];
    lbl_1_bss_49DB8[1] -= v[1];
    lbl_1_bss_49DB8[2] -= v[2];
    return ret;
}
