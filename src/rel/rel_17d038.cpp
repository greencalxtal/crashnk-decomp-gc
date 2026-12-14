// REL unit .text 0x17D038..0x17D2AC (fn_1_17D038): when the index at
// +0x28 is within the +0x2C container's count, its bit is set in the
// container words, and the +0x30 container's count is at least 1,
// resolves the current entry through the table at arg1+0x34 (index
// word from its +0x44 array at the global lbl_80239590's +8 word,
// then the node's current item), copies its 16 floats at +0xC.. into
// the +0x30 container's entry at index (or initializes that entry's
// matrix at +8 through fn_800A66FC when the resolved pointer plus
// 0xC is null), copies the global vec3 at lbl_1_bss_49DB8 and the
// 64-bit counter at lbl_1_bss_49D50 into the entry, and returns
// fn_80136080(arg1, cont20 entry, &vec3). Otherwise returns 2 when
// fn_801362B8(arg1, arg0) returns 2 (with arg0+0x1C present), else 0.
//
// EQUIVALENT: same loads, calls and stores; GC/2.7 register choices
// differ in the resolution chains.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

struct Sub {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void* items;      // +0x10
};

struct BitCont {
    u8 pad00[0x10];
    u32* words;       // +0x10
    s32 count;        // +0x14
};

struct NodeEntry {
    float v[16];      // at +0x0C (accessed via cast offsets below)
};

struct Node {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void** items;     // +0x10
    void* fallback;   // +0x14
    s32 curIndex;     // +0x18
};

struct Table {
    u8 pad00[0x10];
    Sub* sub;         // +0x10
    u8 pad14[0x44 - 0x14];
    u32* indexWords;  // +0x44
};

struct Inner {
    u8 pad00[8];
    s32 f08;          // +0x08
};

struct Obj {
    u8 pad00[0x1C];
    Inner* inner;     // +0x1C
    Sub* cont20;      // +0x20
    BitCont* bits;    // +0x24 (unused here)
    s32 index;        // +0x28
    BitCont* cont2C;  // +0x2C
    Sub* cont30;      // +0x30
};

struct DestEntry {
    u8 pad00[8];
    float v[16];      // +0x08..+0x47
    s32 f48;          // +0x48
    s32 f4C;          // +0x4C
    float v50;        // +0x50
    float v54;        // +0x54
    float v58;        // +0x58
};

struct Global {
    u8 pad00[8];
    s32 f08;          // +0x08
};

struct Pair64 {
    s32 hi;           // +0x00
    s32 lo;           // +0x04
};

struct Vec3 {
    float x, y, z;
};

extern Global* lbl_80239590;
extern Pair64 lbl_1_bss_49D50;
extern Vec3 lbl_1_bss_49DB8;
extern "C" void fn_800A66FC(void* m);
extern "C" s32 fn_801362B8(void* arg1, Obj* arg0);
extern "C" s32 fn_80136080(void* arg1, void* entry, Vec3* vec);

static inline void* resolveCur(Table* table, s32 globalIndex) {
    Node* node = (Node*)((void**)table->sub->items)[table->indexWords[globalIndex]];
    if (node->curIndex >= 0) {
        return node->items[node->curIndex];
    }
    if (node->count != 0) {
        return node->items[node->count - 1];
    }
    return node->fallback;
}

extern "C" s32 fn_1_17D038(Obj* obj, void* arg1) {
    BitCont* contA = obj->cont2C;
    s32 idx = obj->index;
    u32 word = *(u32*)((char*)contA->words + (((u32)idx >> 3) & 0x1FFFFFFC));
    int inRange = idx < contA->count && ((1 << (idx & 0x1F)) & word) != 0 && obj->cont30->count >= 1;
    if (!inRange) {
        s32 value = obj->inner != 0 ? obj->inner->f08 : 0;
        if (value == 0) {
            return 0;
        }
        return fn_801362B8(arg1, obj) == 2 ? 2 : 0;
    }
    Sub* cont30 = obj->cont30;
    DestEntry* dest = (DestEntry*)((void**)cont30->items)[idx];
    Table* table = *(Table**)((char*)arg1 + 0x34);
    s32 globalIndex = lbl_80239590->f08;
    void* cur = resolveCur(table, globalIndex);
    if ((char*)cur + 0xC != 0) {
        void* cur2 = resolveCur(table, globalIndex);
        float* src = (float*)((char*)cur2 + 0x0C);
        dest->v[0] = src[0];
        dest->v[1] = src[1];
        dest->v[2] = src[2];
        dest->v[3] = src[3];
        dest->v[4] = src[4];
        dest->v[5] = src[5];
        dest->v[6] = src[6];
        dest->v[7] = src[7];
        dest->v[8] = src[8];
        dest->v[9] = src[9];
        dest->v[10] = src[10];
        dest->v[11] = src[11];
        dest->v[12] = src[12];
        dest->v[13] = src[13];
        dest->v[14] = src[14];
        dest->v[15] = src[15];
    } else {
        fn_800A66FC((char*)dest + 8);
    }
    dest->v50 = lbl_1_bss_49DB8.x;
    dest->v54 = lbl_1_bss_49DB8.y;
    dest->v58 = lbl_1_bss_49DB8.z;
    dest->f4C = lbl_1_bss_49D50.lo;
    dest->f48 = lbl_1_bss_49D50.hi;
    return fn_80136080(arg1, ((void**)obj->cont20->items)[idx], &lbl_1_bss_49DB8);
}
