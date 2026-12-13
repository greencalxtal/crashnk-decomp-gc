// REL unit .text 0x17E398..0x17E5E0 (fn_1_17E398): when the byte at
// +0x108 is zero, resolves the current entry through the table at
// arg1+0x34 (as in rel_17d038.cpp) into the float block at +0x118
// (or initializes it through fn_800A66FC when the resolved pointer
// plus 0xC is null) when the byte at +0x158 is nonzero, copies the
// 64-bit counter at lbl_1_bss_49D50 into +0xE0/+0xE4, and returns 0.
// Otherwise adds the translation extracted from the matrix at +0x64
// (fn_800A6EFC) into the global vec3 at lbl_1_bss_49DB8, calls
// fn_1_184BC8(arg0+0x1C word, arg1, arg0, vec.z, vec.y+dy, vec.y,
// vec.x+dx) with the updated values, subtracts the translation back
// out, and returns fn_1_184BC8's result.
//
// EQUIVALENT: same loads, calls and stores; GC/2.7 register choices
// differ in the resolution chains.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Sub {
    u8 pad00[8];
    s32 count;        // +0x08
    u8 pad0C[4];
    void* items;      // +0x10
};

struct Node {
    u8 pad00[8];
    s32 count;        // +0x08
    void** items;     // +0x10
    void* fallback;   // +0x14
    s32 curIndex;     // +0x18
};

struct Table {
    u8 pad00[0x10];
    Sub* sub;         // +0x10
    u8 pad14[0x44 - 0x14];
    unsigned int* indexWords;  // +0x44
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

struct Obj {
    u8 pad00[0x1C];
    s32 f1C;          // +0x1C
    u8 pad20[0x64 - 0x20];
    u8 matrix64[0xE0 - 0x64];  // +0x64 matrix sub-object
    s32 fE0;          // +0xE0
    s32 fE4;          // +0xE4
    u8 padE8[0x108 - 0xE8];
    u8 f108;          // +0x108
    u8 pad109[0x118 - 0x109];
    float v118[16];   // +0x118..+0x157
    u8 f158;          // +0x158
};

extern Global* lbl_80239590;
extern Pair64 lbl_1_bss_49D50;
extern Vec3 lbl_1_bss_49DB8;
extern "C" void fn_800A66FC(void* m);
extern "C" void fn_800A6EFC(void* matrix, Vec3* out);
extern "C" s32 fn_1_184BC8(s32 a, void* arg1, Obj* obj, float z, float yNew, float y, float xNew);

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

extern "C" s32 fn_1_17E398(Obj* obj, void* arg1) {
    if (obj->f108 == 0) {
        if (obj->f158 != 0) {
            Table* table = *(Table**)((char*)arg1 + 0x34);
            s32 globalIndex = lbl_80239590->f08;
            void* cur = resolveCur(table, globalIndex);
            if ((char*)cur + 0xC != 0) {
                void* cur2 = resolveCur(table, globalIndex);
                float* src = (float*)((char*)cur2 + 0x0C);
                obj->v118[0] = src[0];
                obj->v118[1] = src[1];
                obj->v118[2] = src[2];
                obj->v118[3] = src[3];
                obj->v118[4] = src[4];
                obj->v118[5] = src[5];
                obj->v118[6] = src[6];
                obj->v118[7] = src[7];
                obj->v118[8] = src[8];
                obj->v118[9] = src[9];
                obj->v118[10] = src[10];
                obj->v118[11] = src[11];
                obj->v118[12] = src[12];
                obj->v118[13] = src[13];
                obj->v118[14] = src[14];
                obj->v118[15] = src[15];
            } else {
                fn_800A66FC(obj->v118);
            }
        }
        obj->fE4 = lbl_1_bss_49D50.lo;
        obj->fE0 = lbl_1_bss_49D50.hi;
        return 0;
    }
    Vec3 sp;
    fn_800A6EFC(obj->matrix64, &sp);
    float z = lbl_1_bss_49DB8.z;
    float yNew = lbl_1_bss_49DB8.y + sp.y;
    float y = lbl_1_bss_49DB8.y;
    float xNew = lbl_1_bss_49DB8.x + sp.x;
    lbl_1_bss_49DB8.x = xNew;
    lbl_1_bss_49DB8.y = yNew;
    lbl_1_bss_49DB8.z = z + sp.z;
    s32 result = fn_1_184BC8(obj->f1C, arg1, obj, z, yNew, y, xNew);
    lbl_1_bss_49DB8.x = lbl_1_bss_49DB8.x - sp.x;
    lbl_1_bss_49DB8.y = lbl_1_bss_49DB8.y - sp.y;
    lbl_1_bss_49DB8.z = lbl_1_bss_49DB8.z - sp.z;
    return result;
}
