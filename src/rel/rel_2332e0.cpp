// main_rel unit .text 0x2332E0-0x2345EC
//
// Segment sweep against the collision meshes. Functions:
//  fn_1_2332E0  ctor of the segment object (vptr, AABB seed, calls 233354)
//  fn_1_233354  copies start/end, computes the normalised direction and length
//  fn_1_2334E8  AABB (min at +0x50, max at +0x60) of start and end
//  fn_1_23357C  triangle-vs-sphere test in the triangle's plane
//  fn_1_23387C  one triangle of an entity mesh against the sweep object
//  fn_1_233D10  sweep of a segment over the entity list (returns hit flag)
//
// Object offsets (sweep object "self"):
//  0x00 vptr, 0x10 start vec4, 0x20 end vec4, 0x30 length, 0x40 dir/hit vec4,
//  0x50 AABB min, 0x60 AABB max, 0x70 hit count, 0xa0..0xdc swept boxes,
//  0xe0 centre, 0xf0 second centre, 0x100 delta, 0x110 length, 0x114 radius,
//  0x118 radius^2, 0x11c best hit parameter, 0x1c entity list, 0x20 entity count.
// Entity offsets: 0x14 type, 0x20/0x30 AABB min/max, 0x54 bit set,
//  0x150 / 0x190 transforms, 0x1d0 group id, 0x1e0 collision mesh.
// Mesh offsets: 0x18 vertex base (16 bytes each), 0x20 triangle count,
// 0x24 index base (u16 triples, stride 6).
//
// Flags (cflags_rel, GC/2.7): -O4 -inline auto -fp hardware.
// Uninitialised reads in retail, kept as documented here:
//  - 233354 stores f3 to +0x4c; f3 is never set in that function. Not written.
//  - 23387C stores f0 to a stack slot; the w of the sphere point is never read.
//  - 233D10 and 23387C store the callee-saved f31 (set by the caller, not by
//    this unit) to +0x10c / +0x3c. Modelled as 0.0f: shortcut: caller's f31,
//    upgrade when the 013ED8 call chain is traced.

#include "fake_tgmath.h"

typedef float f32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern "C" char lbl_1_data_3CF0[];
extern "C" char lbl_1_data_33DF8[];
extern "C" f32 lbl_1_bss_60E74;
extern "C" void* lbl_1_bss_60E68;
extern "C" f32 lbl_1_bss_68C50[3];
extern "C" f32 lbl_1_rodata_17A80;
extern "C" f32 lbl_1_rodata_17A98;
extern "C" f32 lbl_1_rodata_17A9C;
extern "C" f32 lbl_1_rodata_17AA0;

extern "C" void fn_1_28EE64(void* p);
extern "C" void fn_1_2F1D44(f32* out, void* a, void* b);
extern "C" void fn_1_2F1DAC(f32* out, void* a, void* b);
extern "C" void fn_1_28CA70(void* ent, f32* sphere, void* out);
extern "C" void fn_1_236F64(void* p, int size, int tag);
extern "C" u8 fn_1_231854(void* obj, int a, int b);

#define FL(p, off) (*(f32*)((char*)(p) + (off)))
#define WD(p, off) (*(u32*)((char*)(p) + (off)))

static const f32 kF31 = 0.0f;  // shortcut: retail f31 from caller, see header

static const f32* vtx(void* mesh, u16 idx) {
    return (const f32*)(*(char**)((char*)mesh + 0x18) + ((u32)idx << 4));
}

static void normalise3(f32* v, f32 len) {
    if (len != 0.0f) {
        f32 k = lbl_1_rodata_17A98 / len;
        v[0] *= k;
        v[1] *= k;
        v[2] *= k;
    }
}

extern "C" void fn_1_2334E8(void* self) {
    f32 sx = FL(self, 0x10), ex = FL(self, 0x20);
    f32 sy = FL(self, 0x14), ey = FL(self, 0x24);
    f32 sz = FL(self, 0x18), ez = FL(self, 0x28);
    FL(self, 0x50) = (ex < sx) ? ex : sx;
    FL(self, 0x54) = (ey < sy) ? ey : sy;
    FL(self, 0x58) = (ez < sz) ? ez : sz;
    FL(self, 0x60) = (ex > sx) ? ex : sx;
    FL(self, 0x64) = (ey > sy) ? ey : sy;
    FL(self, 0x68) = (ez > sz) ? ez : sz;
    FL(self, 0x5c) = FL(self, 0x1c);
    FL(self, 0x6c) = FL(self, 0x1c);
}

extern "C" void fn_1_233354(void* self, const f32* s, const f32* e) {
    FL(self, 0x10) = s[0];
    FL(self, 0x14) = s[1];
    FL(self, 0x18) = s[2];
    FL(self, 0x1c) = s[3];
    FL(self, 0x20) = e[0];
    FL(self, 0x24) = e[1];
    FL(self, 0x28) = e[2];
    FL(self, 0x2c) = e[3];

    f32 d[3] = {e[0] - s[0], e[1] - s[1], e[2] - s[2]};
    f32 sq = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    f32 len = sq;
    if (sq > 0.0f) {
        len = sqrtf(sq);
    }
    normalise3(d, len);
    FL(self, 0x40) = d[0];
    FL(self, 0x44) = d[1];
    FL(self, 0x48) = d[2];
    // +0x4c: retail stores an unset register here, not reproduced.
    FL(self, 0x30) = len;
    fn_1_2334E8(self);
}

extern "C" void* fn_1_2332E0(void* self, const f32* s, const f32* e) {
    *(void**)self = (void*)lbl_1_data_3CF0;
    *(void**)self = (void*)lbl_1_data_33DF8;
    FL(self, 0x50) = lbl_1_bss_60E74;
    FL(self, 0x54) = lbl_1_bss_60E74;
    FL(self, 0x58) = lbl_1_bss_60E74;
    FL(self, 0x60) = -lbl_1_bss_60E74;
    FL(self, 0x64) = -lbl_1_bss_60E74;
    FL(self, 0x68) = -lbl_1_bss_60E74;
    WD(self, 0x70) = 0;
    fn_1_233354(self, s, e);
    return self;
}

// Triangle (current A plus the three edges) against the sphere at self+0xe0.
extern "C" u8 fn_1_23357C(void* self, void* mesh, u32 tri, const f32* N, const f32* Q) {
    const u16* ti = (const u16*)(*(char**)((char*)mesh + 0x24) + tri * 6);
    const f32* a = vtx(mesh, ti[0]);
    f32 sx = lbl_1_bss_68C50[0];
    f32 sy = lbl_1_bss_68C50[1];
    f32 sz = lbl_1_bss_68C50[2];
    u8 any = 0;
    for (int k = 2; k >= 0; k--) {
        const f32* v = vtx(mesh, ti[k]);
        f32 ex = v[0] - a[0];
        f32 ey = v[1] - a[1];
        f32 ez = v[2] - a[2];
        f32 wx = Q[0] - a[0];
        f32 wy = Q[1] - a[1];
        f32 wz = Q[2] - a[2];
        f32 cx = N[1] * ez - N[2] * ey;
        f32 cy = N[2] * ex - N[0] * ez;
        f32 cz = N[0] * ey - N[1] * ex;
        f32 dot = wz * cz + (wx * cx + wy * cy);
        if (dot > lbl_1_rodata_17A80) {
            any = 1;
            f32 c2 = cy * cy + cx * cx + cz * cz;
            if (dot * dot > FL(self, 0x118) * c2) {
                return 0;
            }
        }
        sx += v[0];
        sy += v[1];
        sz += v[2];
        a = v;
    }
    if (!any) {
        return 1;
    }
    f32 k3 = lbl_1_rodata_17A9C;
    sx *= k3;
    sy *= k3;
    sz *= k3;

    f32 mx;
    {
        const f32* v = vtx(mesh, ti[2]);
        f32 dx = v[0] - sx, dy = v[1] - sy, dz = v[2] - sz;
        mx = dx * dx + dy * dy + dz * dz;
    }
    for (int k = 1; k >= 0; k--) {
        const f32* v = vtx(mesh, ti[k]);
        f32 dx = v[0] - sx, dy = v[1] - sy, dz = v[2] - sz;
        f32 sq = dx * dx + dy * dy + dz * dz;
        if (!(mx > sq)) {
            mx = sq;
        }
    }
    f32 rad = mx;
    if (mx > lbl_1_rodata_17A80) {
        rad = sqrtf(mx);
    }

    f32 R = FL(self, 0x114);
    f32 qx = Q[0] - sx, qy = Q[1] - sy, qz = Q[2] - sz;
    f32 d2 = qx * qx + qy * qy + qz * qz;
    f32 rr = rad + R;
    return d2 <= rr * rr;
}

// One triangle of entity ent's mesh against the sweep object self.
extern "C" u8 fn_1_23387C(void* self, void* ent, u32 tri) {
    void* mesh = *(void**)((char*)ent + 0x1e0);
    const u16* ti = (const u16*)(*(char**)((char*)mesh + 0x24) + tri * 6);
    const f32* v0 = vtx(mesh, ti[0]);
    const f32* v1 = vtx(mesh, ti[1]);
    const f32* v2 = vtx(mesh, ti[2]);

    f32 e1[3] = {v1[0] - v0[0], v1[1] - v0[1], v1[2] - v0[2]};
    f32 e2[3] = {v2[0] - v0[0], v2[1] - v0[1], v2[2] - v0[2]};
    f32 N[3] = {
        e1[1] * e2[2] - e1[2] * e2[1],
        e1[2] * e2[0] - e1[0] * e2[2],
        e1[0] * e2[1] - e1[1] * e2[0],
    };
    f32 l2 = N[0] * N[0] + N[1] * N[1] + N[2] * N[2];
    f32 l = l2;
    if (l2 > lbl_1_rodata_17A80) {
        l = sqrtf(l2);
    }
    normalise3(N, l);

    const f32* C = (const f32*)((char*)self + 0xe0);
    f32 dist = (C[2] - v0[2]) * N[2] + ((C[0] - v0[0]) * N[0] + (C[1] - v0[1]) * N[1]);
    f32 R = FL(self, 0x114);

    if (fabs(dist) < R) {
        if (!fn_1_23357C(self, mesh, tri, N, C)) {
            return 0;
        }
        FL(self, 0x11c) = lbl_1_rodata_17A80;
        FL(self, 0x30) = FL(self, 0x60);
        FL(self, 0x34) = FL(self, 0x64);
        FL(self, 0x38) = FL(self, 0x68);
        FL(self, 0x3c) = FL(self, 0x6c);
        FL(self, 0x50) = lbl_1_rodata_17A80;
        fn_1_28EE64(ent);
        f32 o[4];
        fn_1_2F1D44(o, (char*)ent + 0x150, N);
        FL(self, 0x40) = o[0];
        FL(self, 0x44) = o[1];
        FL(self, 0x48) = o[2];
        FL(self, 0x4c) = o[3];
        WD(self, 0x54) = WD(ent, 0x1d0);
        return 1;
    }

    const f32* P2 = (const f32*)((char*)self + 0xf0);
    f32 dP = (P2[2] - v0[2]) * N[2] + ((P2[0] - v0[0]) * N[0] + (P2[1] - v0[1]) * N[1]);
    bool opp = (dist >= lbl_1_rodata_17A80) ? (dP < lbl_1_rodata_17A80) : (dP > lbl_1_rodata_17A80);
    f32 ad = fabs(dist);
    f32 ap = fabs(dP);
    if (!opp && ap > R) {
        return 0;
    }
    f32 t;
    if (opp) {
        t = (ad - R) / (ad + ap);
    } else {
        t = ((ad - ap) - (R - ap)) / (ad - ap);
    }
    f32 hitT = FL(self, 0x110) * t;
    if (!(hitT >= FL(self, 0x11c))) {
        return 0;
    }
    f32 Pt[3] = {
        C[0] + t * FL(self, 0x100),
        C[1] + t * FL(self, 0x104),
        C[2] + t * FL(self, 0x108),
    };
    if (!fn_1_23357C(self, mesh, tri, N, Pt)) {
        return 0;
    }
    FL(self, 0x11c) = hitT;
    FL(self, 0x30) = FL(self, 0x60) + t * FL(self, 0x80);
    FL(self, 0x34) = FL(self, 0x64) + t * FL(self, 0x84);
    FL(self, 0x38) = FL(self, 0x68) + t * FL(self, 0x88);
    FL(self, 0x3c) = kF31;
    fn_1_28EE64(ent);
    f32 o[4];
    fn_1_2F1D44(o, (char*)ent + 0x150, N);
    FL(self, 0x40) = o[0];
    FL(self, 0x44) = o[1];
    FL(self, 0x48) = o[2];
    FL(self, 0x4c) = o[3];
    FL(self, 0x50) = hitT;
    WD(self, 0x54) = WD(ent, 0x1d0);
    return 0;
}

static bool groupOk(void* ent, u32 maskB) {
    if (maskB == 0) {
        return true;
    }
    u32 g = WD(ent, 0x1d0);
    if (g == 0) {
        return true;
    }
    return g < 32 && (maskB & (1u << g)) != 0;
}

static bool bitsOk(void* ent, u32 maskA) {
    if (maskA == 0) {
        return true;
    }
    u32 b = WD(ent, 0x54);
    if (b == 0) {
        return true;
    }
    for (int i = 0; i < 32; i++) {
        if ((maskA & (1u << i)) == 0) {
            continue;
        }
        for (int j = 0; j < 32; j++) {
            if ((b & (1u << j)) != 0 && fn_1_231854(lbl_1_bss_60E68, i + 1, j + 1)) {
                return true;
            }
        }
    }
    return false;
}

static bool boxOverlap(void* self, void* ent) {
    for (int a = 0; a < 3; a++) {
        f32 emin = FL(ent, 0x20 + 4 * a);
        f32 emax = FL(ent, 0x30 + 4 * a);
        bool hiOk = FL(self, 0xb0 + 4 * a) >= emin || FL(self, 0xd0 + 4 * a) >= emin;
        bool loOk = FL(self, 0xa0 + 4 * a) <= emax || FL(self, 0xc0 + 4 * a) <= emax;
        if (!hiOk || !loOk) {
            return false;
        }
    }
    return true;
}

// Shared tail of the type-0x400 and type-4 paths: transforms the two sweep ends
// into the entity frame and derives the delta at +0x100.
static void transformEnds(void* self, void* ent, f32* outA, f32* outB) {
    fn_1_28EE64(ent);
    fn_1_2F1DAC(outA, (char*)ent + 0x190, (char*)self + 0x60);
    for (int i = 0; i < 4; i++) {
        FL(self, 0xe0 + 4 * i) = outA[i];
    }
    fn_1_28EE64(ent);
    fn_1_2F1DAC(outB, (char*)ent + 0x190, (char*)self + 0x70);
    for (int i = 0; i < 4; i++) {
        FL(self, 0xf0 + 4 * i) = outB[i];
    }
    for (int i = 0; i < 3; i++) {
        FL(self, 0x100 + 4 * i) = FL(self, 0xf0 + 4 * i) - FL(self, 0xe0 + 4 * i);
    }
    FL(self, 0x10c) = kF31;
}

// Sweep the segment (start s, end e, radius) over the entity list.
extern "C" u8 fn_1_233D10(void* self, const f32* s, const f32* e, u32 maskA, u32 maskB, f32 radius) {
    for (int i = 0; i < 4; i++) {
        FL(self, 0x60 + 4 * i) = s[i];
        FL(self, 0x70 + 4 * i) = e[i];
    }
    for (int i = 0; i < 3; i++) {
        FL(self, 0x80 + 4 * i) = FL(self, 0x70 + 4 * i) - FL(self, 0x60 + 4 * i);
    }
    FL(self, 0x8c) = radius;
    for (int i = 0; i < 4; i++) {
        FL(self, 0x90 + 4 * i) = FL(self, 0x80 + 4 * i);
    }
    f32 dx = FL(self, 0x90), dy = FL(self, 0x94), dz = FL(self, 0x98);
    f32 sq = dx * dx + dy * dy + dz * dz;
    f32 len = sq;
    if (sq > lbl_1_rodata_17A80) {
        len = sqrtf(sq);
    }
    f32 dn[3] = {dx, dy, dz};
    normalise3(dn, len);
    FL(self, 0x90) = dn[0];
    FL(self, 0x94) = dn[1];
    FL(self, 0x98) = dn[2];
    FL(self, 0x110) = len;
    FL(self, 0x114) = radius;
    FL(self, 0x118) = radius * radius;
    FL(self, 0x11c) = radius + (len + radius);

    for (int i = 0; i < 4; i++) {
        FL(self, 0xa0 + 4 * i) = s[i];
        FL(self, 0xb0 + 4 * i) = s[i];
        FL(self, 0xc0 + 4 * i) = e[i];
        FL(self, 0xd0 + 4 * i) = e[i];
    }
    for (int i = 0; i < 3; i++) {
        FL(self, 0xa0 + 4 * i) -= radius;
        FL(self, 0xb0 + 4 * i) += radius;
        FL(self, 0xc0 + 4 * i) -= radius;
        FL(self, 0xd0 + 4 * i) += radius;
    }

    u32 count = WD(self, 0x20);
    void** list = *(void***)((char*)self + 0x1c);
    for (u32 n = 0; n < count; n++) {
        char* ent = (char*)list[n];
        if (!groupOk(ent, maskB) || !bitsOk(ent, maskA)) {
            continue;
        }
        s32 type = (s32)WD(ent, 0x14);
        if (type == 0x400) {
            if (!boxOverlap(self, ent)) {
                continue;
            }
            f32 oa[4], ob[4];
            transformEnds(self, ent, oa, ob);
            void* mesh = *(void**)(ent + 0x1e0);
            s32 nTri = *(s32*)((char*)mesh + 0x20);
            for (s32 t = 0; t < nTri; t++) {
                if (fn_1_23387C(self, ent, (u32)t)) {
                    return 1;
                }
            }
        } else if (type == 4) {
            if (!boxOverlap(self, ent)) {
                continue;
            }
            f32 oa[4], ob[4];
            transformEnds(self, ent, oa, ob);
            f32 ex = FL(self, 0x100), ey = FL(self, 0x104), ez = FL(self, 0x108);
            f32 dl2 = ex * ex + ey * ey + ez * ez;
            f32 dl = dl2;
            if (dl2 > lbl_1_rodata_17A80) {
                dl = sqrtf(dl2);
            }
            f32 sphere[4] = {
                FL(self, 0xe0) + lbl_1_rodata_17AA0 * ex,
                FL(self, 0xe4) + lbl_1_rodata_17AA0 * ey,
                FL(self, 0xe8) + lbl_1_rodata_17AA0 * ez,
                FL(self, 0x114) + dl,
            };
            struct {
                void* arr;
                u32 cnt;
                u32 cap;
            } q = {0, 0, 0x80000000u};
            fn_1_28CA70(ent, sphere, &q);
            for (u32 j = 0; j < q.cnt; j++) {
                u32 tri = ((u32*)q.arr)[2 * j];
                if (fn_1_23387C(self, ent, tri)) {
                    if (!(q.cap & 0x80000000u)) {
                        fn_1_236F64(q.arr, (int)(q.cap << 3), 4);
                    }
                    return 1;
                }
            }
            if (!(q.cap & 0x80000000u)) {
                fn_1_236F64(q.arr, (int)(q.cap << 3), 4);
            }
        }
    }
    return FL(self, 0x11c) <= FL(self, 0x110);
}
