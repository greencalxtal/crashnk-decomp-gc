// main_rel unit .text 0xFF3C-0x1040C
// World position of a node: follow single-child chains down to a node that has one.

struct Mtx;
struct Vec3 {
    float x, y, z;
};
struct Meta {
    char pad[0x24];
    unsigned long flags;
};
struct Node {
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c();
    virtual int childCount();
    virtual Node* child(int i);
};

extern "C" {
extern Meta* lbl_802422C8;
extern Meta* lbl_1_bss_49760;
extern const float lbl_1_rodata_188;
void fn_80134DAC(void);
void fn_1_17DE74();
unsigned char fn_8005A5AC(void* obj, void* meta);
void fn_800A8D9C(const Mtx* m, const Vec3* in, Vec3* out, long count);
void fn_800A6EFC(void* matrix, float* out);
unsigned char fn_1_1058C(const Meta* meta);
Meta* fn_1_10540();
Meta* fn_1_104E0();
Meta* fn_1_10494();
Meta* fn_1_10430();
void fn_1_10530(Vec3* v, float x, float y, float z);
void fn_1_10484(Vec3* v, float x, float y, float z);
void fn_1_1052C(Node* node, int i);
const Mtx* fn_1_1047C(Node* node);
void fn_1_1040C(Node* node, Vec3* out);
}

inline Meta* TransformMeta() {
    if (lbl_802422C8 == 0 || !(lbl_802422C8->flags & 4)) {
        fn_80134DAC();
    }
    return lbl_802422C8;
}

inline Meta* MatrixMeta() {
    if (lbl_1_bss_49760 == 0 || !(lbl_1_bss_49760->flags & 4)) {
        fn_1_17DE74();
    }
    return lbl_1_bss_49760;
}

// Same two getters with the flag test left out of line.
inline Meta* TransformMetaCall() {
    if (lbl_802422C8 == 0 || !fn_1_1058C(lbl_802422C8)) {
        fn_80134DAC();
    }
    return lbl_802422C8;
}

inline Meta* MatrixMetaCall() {
    if (lbl_1_bss_49760 == 0 || !fn_1_1058C(lbl_1_bss_49760)) {
        fn_1_17DE74();
    }
    return lbl_1_bss_49760;
}

inline void Origin(const Mtx* m, Vec3* out) {
    Vec3 origin;
    origin.x = origin.y = origin.z = lbl_1_rodata_188;
    fn_800A8D9C(m, &origin, out, 1);
}

// Retail unrolls five levels of the recursion, calling more of the accessors out of
// line the deeper it gets; each level is written out so the calls stay the same.
extern "C" bool fn_1_FF3C(Node* node, Vec3* out) {
    // level 0
    if (fn_8005A5AC(node, TransformMeta())) {
        Origin((const Mtx*)((char*)node + 0x20), out);
        return true;
    }
    if (fn_8005A5AC(node, MatrixMeta())) {
        fn_800A6EFC((char*)node + 0x64, (float*)out);
        return true;
    }
    if (node->childCount() != 1) {
        return false;
    }
    node = node->child(0);

    // level 1
    if (fn_8005A5AC(node, TransformMeta())) {
        Origin((const Mtx*)((char*)node + 0x20), out);
        return true;
    }
    if (fn_8005A5AC(node, MatrixMeta())) {
        fn_800A6EFC((char*)node + 0x64, (float*)out);
        return true;
    }
    if (node->childCount() != 1) {
        return false;
    }
    node = node->child(0);

    // level 2
    if (fn_8005A5AC(node, TransformMetaCall())) {
        Origin((const Mtx*)((char*)node + 0x20), out);
        return true;
    }
    if (fn_8005A5AC(node, MatrixMetaCall())) {
        fn_800A6EFC((char*)node + 0x64, (float*)out);
        return true;
    }
    if (node->childCount() != 1) {
        return false;
    }
    node = node->child(0);

    // level 3
    if (fn_8005A5AC(node, fn_1_10540())) {
        Vec3 origin;
        fn_1_10530(&origin, lbl_1_rodata_188, lbl_1_rodata_188, lbl_1_rodata_188);
        fn_1_1052C(node, 0);
        fn_800A8D9C((const Mtx*)((char*)node + 0x20), &origin, out, 1);
        return true;
    }
    if (fn_8005A5AC(node, fn_1_104E0())) {
        fn_800A6EFC((char*)node + 0x64, (float*)out);
        return true;
    }
    if (node->childCount() != 1) {
        return false;
    }
    node = node->child(0);

    // level 4
    if (fn_8005A5AC(node, fn_1_10494())) {
        Vec3 origin;
        fn_1_10484(&origin, lbl_1_rodata_188, lbl_1_rodata_188, lbl_1_rodata_188);
        fn_800A8D9C(fn_1_1047C(node), &origin, out, 1);
        return true;
    }
    if (fn_8005A5AC(node, fn_1_10430())) {
        fn_1_1040C(node, out);
        return true;
    }
    if (node->childCount() != 1) {
        return false;
    }
    return fn_1_FF3C(node->child(0), out);
}
