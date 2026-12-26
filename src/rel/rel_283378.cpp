// REL unit .text 0x283378..0x284574 (from auto/tu_283378):
// a BVH over the triangle index groups at src+0x24 (src+0x20 entries of 6
// bytes). fn_1_283378 builds the index array, the root through fn_1_283594
// and the root bounds through fn_1_283CA0.
// Node (0x44 bytes): {+0 child0, +4 child1, +8 u16 index pointer,
// +0xC..+0x24 seven min floats, +0x28..+0x40 seven max floats}.
// fn_1_283594: allocate a node, init the box from lbl_1_bss_66CA4, then for
// 0 indices free and return null, 1 index store it and its projected box
// through fn_1_2824DC, else compute centroid/variance (fn_1_283904), split
// along the widest axis (fn_1_283AB8) and recurse on both halves.
// fn_1_2824DC/28262C are the plane projection helpers of rel_2824d4.

#pragma dont_inline on

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec {
    u32 cap;
    u32 count;
    char* data;
};

struct Node {
    Node* child0;
    Node* child1;
    u16* indices;
    f32 min[7];
    f32 max[7];
};

extern f32 lbl_1_bss_66CA4;
extern f32 lbl_1_bss_68C50[4];
extern char lbl_1_data_363F0[];

extern "C" {
void* fn_1_236D64(u32 size, int align);
void fn_1_236D24(void* p);
void fn_1_236F64(void* p, u32 size, int n);
void fn_1_2574E0(Vec* v, s32 n, void* alloc);
void fn_1_23A1C8(void* list, void* at, int n, void* item, ...);
void fn_1_2824DC(f32* out, void* verts, u16* indices);
u8 fn_1_28262C(f32* mins, void* planes);
u32 fn_1_237424(s32 i);
f32 fn_1_237474(s32 i);
}

extern "C" void fn_1_283904(f32* varOut, void** unusedR4, char* verts, Vec* list,
                            f32* meanOut);
extern "C" void fn_1_283AB8(void* unusedR3, void* verts, Vec* list, s32 axis,
                            Vec* outA, Vec* outB, f32 pivot); // retail ignores r3

extern "C" Node* fn_1_283594(void** tree, void* mesh, Vec* list, Node* parent);
extern "C" void fn_1_283CA0(f32* out, void* tree, Node* node);
extern "C" void fn_1_283C44(void* tree, Node* node);
extern "C" Node* fn_1_284040(void** tree, void* mesh, s32 index, Node* parent);

extern "C" void** fn_1_283378(void** out, char* src) {
    Vec list;
    s32 n = *(s32*)(src + 0x20);
    s32 i;
    list.cap = 0;
    list.count = 0;
    list.data = 0;
    fn_1_2574E0(&list, n, lbl_1_data_363F0);
    for (i = 0; i < n; i++) {
        ((void**)list.data)[i] = (char*)*(void**)(src + 0x24) + i * 6;
    }
    *out = fn_1_283594(out, *(void**)(src + 0x18), &list, 0);
    {
        f32 bounds[14];
        fn_1_283CA0(bounds, out, (Node*)*out);
    }
    if (list.data != 0) {
        fn_1_236D24(list.data);
    }
    return out;
}

extern "C" Node* fn_1_283538(Node* node, s16 flag) {
    if (node != 0) {
        fn_1_283C44((void*)node, (Node*)*(void**)node);
        if (flag > 0) {
            fn_1_236F64(node, 4, 0x15);
        }
    }
    return node;
}

extern "C" Node* fn_1_283594(void** tree, void* mesh, Vec* list, Node* parent) {
    Node* node;
    Vec left;
    Vec right;
    f32 var[4];
    f32 center[4];
    s32 axis;
    node = (Node*)fn_1_236D64(0x44, 0x15);
    if (node != 0) {
        f32 v = lbl_1_bss_66CA4;
        s32 i;
        node->child0 = 0;
        node->child1 = 0;
        node->indices = 0;
        for (i = 0; i < 7; i++) {
            node->min[i] = v;
            node->max[i] = -v;
        }
    }
    if (list->count == 0) {
        return 0;
    }
    if (list->count == 1) {
        node->indices = *(u16**)list->data;
        fn_1_2824DC(node->min, mesh, node->indices);
        return node;
    }
    fn_1_283904(var, tree, (char*)mesh, list, center);
    if (var[0] > var[1] && var[0] > var[2]) {
        axis = 0;
    } else if (var[1] > var[0] && var[1] > var[2]) {
        axis = 1;
    } else {
        axis = 2;
    }
    left.cap = 0;
    left.count = 0;
    left.data = 0;
    right.cap = 0;
    right.count = 0;
    right.data = 0;
    fn_1_283AB8(tree, mesh, list, axis, &left, &right, center[axis]);
    if (left.count == 0) {
        fn_1_23A1C8(&left, left.data + left.count * 4, 1,
                    right.data + (right.count - 1) * 4, left.data);
        right.count -= 1;
    }
    if (right.count == 0) {
        fn_1_23A1C8(&right, right.data + right.count * 4, 1,
                    left.data + (left.count - 1) * 4, right.data);
        left.count -= 1;
    }
    node->child0 = fn_1_283594(tree, mesh, &right, node);
    node->child1 = fn_1_283594(tree, mesh, &left, node);
    if (left.data != 0) {
        fn_1_236D24(left.data);
    }
    if (right.data != 0) {
        fn_1_236D24(right.data);
    }
    return node;
}

extern "C" void fn_1_283904(f32* varOut, void** unusedR4, char* verts, Vec* list,
                            f32* meanOut) {
    f32 sx, sy, sz;
    u32 count = list->count;
    char** it = (char**)list->data;
    s32 i;
    meanOut[0] = lbl_1_bss_68C50[0];
    meanOut[1] = lbl_1_bss_68C50[1];
    meanOut[2] = lbl_1_bss_68C50[2];
    meanOut[3] = lbl_1_bss_68C50[3];
    sx = lbl_1_bss_68C50[0];
    sy = lbl_1_bss_68C50[1];
    sz = lbl_1_bss_68C50[2];
    for (i = 0; i < (s32)count; i++) {
        u16* tri = (u16*)*it;
        char* v0;
        char* v1;
        char* v2;
        f32 cx, cy, cz;
        it++;
        v0 = verts + tri[0] * 0x10;
        v1 = verts + tri[1] * 0x10;
        v2 = verts + tri[2] * 0x10;
        cx = 0.33333334f * ((*(f32*)(v0 + 0) + *(f32*)(v1 + 0)) +
                           *(f32*)(v2 + 0));
        cy = 0.33333334f * ((*(f32*)(v0 + 4) + *(f32*)(v1 + 4)) +
                           *(f32*)(v2 + 4));
        cz = 0.33333334f * ((*(f32*)(v0 + 8) + *(f32*)(v1 + 8)) +
                           *(f32*)(v2 + 8));
        meanOut[0] += cx;
        sx += cx * cx;
        sy += cy * cy;
        sz += cz * cz;
        meanOut[1] += cy;
        meanOut[2] += cz;
    }
    {
        f32 inv = 1.0f / (f32)count;
        meanOut[0] *= inv;
        meanOut[1] *= inv;
        meanOut[2] *= inv;
        varOut[0] = sx * inv - meanOut[0] * meanOut[0];
        varOut[1] = sy * inv - meanOut[1] * meanOut[1];
        varOut[2] = sz * inv - meanOut[2] * meanOut[2];
        varOut[3] = 0.0f;
    }
}

extern "C" void fn_1_283AB8(void* unusedR3, void* verts, Vec* list, s32 axis,
                            Vec* outA, Vec* outB, f32 pivot) {
    u32 i;
    for (i = 0; i < list->count; i++) {
        u16* tri = ((u16**)list->data)[i];
        char* v0 = (char*)verts + tri[0] * 0x10;
        char* v1 = (char*)verts + tri[1] * 0x10;
        char* v2 = (char*)verts + tri[2] * 0x10;
        f32 c[3];
        c[0] = 0.33333334f * ((*(f32*)(v0 + 0) + *(f32*)(v1 + 0)) +
                             *(f32*)(v2 + 0));
        c[1] = 0.33333334f * ((*(f32*)(v0 + 4) + *(f32*)(v1 + 4)) +
                             *(f32*)(v2 + 4));
        c[2] = 0.33333334f * ((*(f32*)(v0 + 8) + *(f32*)(v1 + 8)) +
                             *(f32*)(v2 + 8));
        if (c[axis] < pivot) {
            fn_1_23A1C8(outB, outB->data + outB->count * 4, 1, &tri);
        } else {
            fn_1_23A1C8(outA, outA->data + outA->count * 4, 1, &tri);
        }
    }
}

extern "C" void fn_1_283C44(void* tree, Node* node) {
    if (node != 0) {
        fn_1_283C44(tree, node->child1);
        fn_1_283C44(tree, node->child0);
        fn_1_236F64(node, 0x44, 0x15);
    }
}

extern "C" void fn_1_283CA0(f32* out, void* tree, Node* node) {
    if (node->child0 == 0 && node->child1 == 0) {
        s32 i;
        for (i = 0; i < 14; i++) {
            out[i] = ((f32*)node)[3 + i];
        }
        return;
    }
    {
        f32 a[14];
        f32 b[14];
        s32 i;
        fn_1_283CA0(a, tree, node->child0);
        fn_1_283CA0(b, tree, node->child1);
        for (i = 0; i < 7; i++) {
            out[i] = (a[i] < b[i]) ? a[i] : b[i];
            out[i + 7] = (a[i + 7] > b[i + 7]) ? a[i + 7] : b[i + 7];
        }
        for (i = 0; i < 14; i++) {
            ((f32*)node)[3 + i] = out[i];
        }
    }
}

extern "C" void fn_1_283FD8(void** slot, void* mesh, s32 index) {
    if (*slot != 0) {
        fn_1_283C44(slot, (Node*)*slot);
    }
    *slot = fn_1_284040(slot, mesh, index, 0);
}

extern "C" Node* fn_1_284040(void** tree, void* mesh, s32 index, Node* parent) {
    Node* node = (Node*)fn_1_236D64(0x44, 0x15);
    u32 bits;
    s32 i;
    if (node != 0) {
        f32 v = lbl_1_bss_66CA4;
        node->child0 = 0;
        node->child1 = 0;
        node->indices = 0;
        for (i = 0; i < 7; i++) {
            node->min[i] = v;
            node->max[i] = -v;
        }
    }
    bits = fn_1_237424(index);
    for (i = 0; i < 7; i++) {
        node->min[i] = fn_1_237474(index);
    }
    for (i = 0; i < 7; i++) {
        node->max[i] = fn_1_237474(index);
    }
    if (bits >> 31) {
        node->child0 = fn_1_284040(tree, mesh, index, 0);
    }
    if ((bits >> 30) & 1) {
        node->child1 = fn_1_284040(tree, mesh, index, 0);
    }
    if ((bits >> 31) == 0 && ((bits >> 30) & 1) == 0) {
        node->indices = (u16*)((char*)*(void**)((char*)mesh + 0x24) +
                              (bits & 0x0FFFFFFF) * 6);
        fn_1_2824DC(node->min, *(void**)((char*)mesh + 0x18), node->indices);
    }
    return node;
}

extern "C" u8 fn_1_284264(void* tree, char* box, Vec* out, Node* node) {
    if (node == 0) {
        return 0;
    }
    if (node->max[0] < *(f32*)(box + 0x00) ||
        node->min[0] > *(f32*)(box + 0x1C) ||
        node->max[1] < *(f32*)(box + 0x04) ||
        node->min[1] > *(f32*)(box + 0x20) ||
        node->max[2] < *(f32*)(box + 0x08) ||
        node->min[2] > *(f32*)(box + 0x24) ||
        node->max[3] < *(f32*)(box + 0x0C) ||
        node->min[3] > *(f32*)(box + 0x28) ||
        node->max[4] < *(f32*)(box + 0x10) ||
        node->min[4] > *(f32*)(box + 0x2C) ||
        node->max[5] < *(f32*)(box + 0x14) ||
        node->min[5] > *(f32*)(box + 0x30) ||
        node->max[6] < *(f32*)(box + 0x18) ||
        node->min[6] > *(f32*)(box + 0x34)) {
        return 0;
    }
    if (node->child0 == 0 && node->child1 == 0) {
        u16* idx = node->indices;
        fn_1_23A1C8(out, out->data + out->count * 4, 1, &idx);
        return 1;
    }
    {
        u8 r1 = fn_1_284264(tree, box, out, node->child1);
        u8 r2 = fn_1_284264(tree, box, out, node->child0);
        return r1 | r2;
    }
}

extern "C" u8 fn_1_284468(void* tree, char* planes, Vec* out, Node* node) {
    if (node == 0) {
        return 0;
    }
    if (fn_1_28262C(node->min, planes) == 0) {
        return 0;
    }
    if (node->child0 == 0 && node->child1 == 0) {
        u16* idx = node->indices;
        fn_1_23A1C8(out, out->data + out->count * 4, 1, &idx);
        return 1;
    }
    {
        u8 r1 = fn_1_284468(tree, planes, out, node->child0);
        u8 r2 = fn_1_284468(tree, planes, out, node->child1);
        return r1 || r2;
    }
}

#pragma dont_inline off
