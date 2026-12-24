// REL unit .text 0x281954..0x281F74: Havok face/edge visibility test.
// Walks a face list and tests the current triangle (curTri) against each
// candidate triangle in tris.  Flag bits 0-1 pick the mode: 0 tests a single
// vertex of curTri (its two edge directions, transformed by xform, must not
// face the plane normal), 1 tests a shared edge and checks the opposite
// vertex against the plane.  Any other mode returns 1.  The plane is
// normal[0..2] plus point[12..14] (byte offsets 0x0 and 0x30).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

struct Vec4 {
    float x, y, z, w;
};

struct FaceRef {
    s32 tri;   // index into the triangle table (6-byte entries)
    s32 unk4;
};

struct FaceList {
    FaceRef *items;  // 0x0
    s32 count;       // 0x4
};

extern "C" {
extern float lbl_1_rodata_1ABE0;
void fn_1_2F1D44(float *out, void *xform, void *dir);
void fn_1_2F1DAC(float *out, void *xform, void *point);
}

// Dot product in the operand order the retail fmadds chain uses.
static inline float planeDot(const float *n, const float *v) {
    return n[1] * v[1] + n[0] * v[0] + n[2] * v[2];
}

// Edge directions from vertex self to a and b, transformed by xform.
// Returns 1 when either faces along the plane normal.
static int edgeFaces(const float *plane, void *xform, const Vec4 *self, const Vec4 *a, const Vec4 *b) {
    float d1[3], d2[3], o1[3], o2[3];
    d1[0] = a->x - self->x;
    d1[1] = a->y - self->y;
    d1[2] = a->z - self->z;
    d2[0] = b->x - self->x;
    d2[1] = b->y - self->y;
    d2[2] = b->z - self->z;
    fn_1_2F1D44(o1, xform, d1);
    fn_1_2F1D44(o2, xform, d2);
    if (planeDot(plane, o1) > lbl_1_rodata_1ABE0) {
        return 1;
    }
    return planeDot(plane, o2) > lbl_1_rodata_1ABE0;
}

static int triHasVert(const u16 *tri, u16 v) {
    return v == tri[0] || v == tri[1] || v == tri[2];
}

extern "C" s32 fn_1_281954(const float *plane, const u16 *curTri, const Vec4 *verts, const u8 *flags,
                          const u16 *tris, const FaceList *list, void *xform) {
    const u32 kind = *flags & 3;
    s32 i;

    if (kind == 2) {
        return 1;
    }

    if (kind == 0) {
        // Single-vertex mode: vertex key is curTri[(flags >> 2) & 3].
        const u16 key = curTri[(*flags >> 2) & 3];
        for (i = 0; i < list->count; i++) {
            const u16 *tri = tris + list->items[i].tri * 3;
            if (tri == 0) {
                continue;
            }
            if (key == tri[0] && edgeFaces(plane, xform, &verts[tri[0]], &verts[tri[1]], &verts[tri[2]])) {
                return 0;
            }
            if (key == tri[1] && edgeFaces(plane, xform, &verts[tri[1]], &verts[tri[0]], &verts[tri[2]])) {
                return 0;
            }
            if (key == tri[2] && edgeFaces(plane, xform, &verts[tri[2]], &verts[tri[1]], &verts[tri[0]])) {
                return 0;
            }
        }
    }

    if (kind == 1) {
        // Edge mode: e0 and e1 are the two shared vertices of curTri.
        const u16 e0 = curTri[(*flags >> 2) & 3];
        const u16 e1 = curTri[(*flags >> 4) & 3];
        for (i = 0; i < list->count; i++) {
            const u16 *tri = tris + list->items[i].tri * 3;
            float q[3];
            u16 third;
            if (tri == curTri) {
                continue;
            }
            if (!triHasVert(tri, e0) || !triHasVert(tri, e1)) {
                continue;
            }
            if (e0 != tri[0] && e1 != tri[0]) {
                third = tri[0];
            } else if (e0 != tri[1] && e1 != tri[1]) {
                third = tri[1];
            } else {
                third = tri[2];
            }
            fn_1_2F1DAC(q, xform, (void *)&verts[third]);
            {
                const float d[3] = {q[0] - plane[12], q[1] - plane[13], q[2] - plane[14]};
                if (planeDot(plane, d) > lbl_1_rodata_1ABE0) {
                    return 0;
                }
            }
        }
    }

    return 1;
}
