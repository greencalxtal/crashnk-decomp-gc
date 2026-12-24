// ig unit .text 0x800D52D4-0x800D6498: methods of the point sprite / quad list
// class of igPointSpriteExt (instance size 0x188). Each sprite is 6 vertices of
// the vertex array at +0x18; +0x14 is the graphics context.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define ARRAY(self) FLD(void*, self, 0x18)
#define GFX(self) FLD(void*, self, 0x14)

struct Vec2f { igF32 x, y; };
struct Vec3f { igF32 x, y, z; };
struct Vec4f { igF32 x, y, z, w; };

struct igVertexArray {
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual igU32 m54(igU32* format, igU32 count, void* arg, igU32 flags);
    virtual igU32* m58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void m68(igS32 i, const Vec3f* v);
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void m98(igS32 i, void* v);
    virtual void m9C(igS32 i, void* v);
    virtual void* mA0(igS32 i, void* v);
    virtual void* mA4(igS32 i, void* v);
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void mBC(igU32 set, igS32 i, void* uv);
    virtual void* mC0(igU32 set, igS32 i, void* out);
    virtual void* mC4(igU32 set, igS32 i, void* out);
    virtual void* mC8(void* a, void* b);
    virtual void vCC();
    virtual void* mD0(igU32 a, Vec2f* uv);
};
struct igGfx {
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual igU32 mBC();
    virtual void vC0();
    virtual void vC4();
    virtual void mC8(igU32 viewport, igS32* w, igS32* h);
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual void vE0();
    virtual void vE4();
    virtual void* mE8();
    virtual void vEC();
    virtual void vF0();
    virtual void vF4();
    virtual void vF8();
    virtual void vFC();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void m10C(igU32 prim, igS32 count, igS32 first);
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11C();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12C();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual void v13C();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void v14C();
    virtual void v150();
    virtual void v154();
    virtual void v158();
    virtual void v15C();
    virtual void v160();
    virtual void v164();
    virtual void v168();
    virtual void v16C();
    virtual void v170();
    virtual void v174();
    virtual void v178();
    virtual void v17C();
    virtual void v180();
    virtual void v184();
    virtual void v188();
    virtual void v18C();
    virtual void v190();
    virtual void v194();
    virtual void v198();
    virtual void v19C();
    virtual void v1A0();
    virtual void v1A4();
    virtual void v1A8();
    virtual void v1AC();
    virtual void v1B0();
    virtual void v1B4();
    virtual void v1B8();
    virtual void v1BC();
    virtual void v1C0();
    virtual void v1C4();
    virtual void v1C8();
    virtual void v1CC();
    virtual void v1D0();
    virtual void v1D4();
    virtual void v1D8();
    virtual void v1DC();
    virtual void v1E0();
    virtual void v1E4();
    virtual void v1E8();
    virtual void v1EC();
    virtual void v1F0();
    virtual void v1F4();
    virtual void v1F8();
    virtual void v1FC();
    virtual void v200();
    virtual void v204();
    virtual void v208();
    virtual void v20C();
    virtual void v210();
    virtual void v214();
    virtual void v218();
    virtual void v21C();
    virtual void v220();
    virtual void v224();
    virtual void v228();
    virtual void v22C();
    virtual void v230();
    virtual void v234();
    virtual void v238();
    virtual void v23C();
    virtual void v240();
    virtual void v244();
    virtual void v248();
    virtual void v24C();
    virtual void v250();
    virtual void v254();
    virtual void v258();
    virtual void v25C();
    virtual void v260();
    virtual void v264();
    virtual void v268();
    virtual void v26C();
    virtual void v270();
    virtual void v274();
    virtual void v278();
    virtual void v27C();
    virtual void v280();
    virtual void v284();
    virtual void v288();
    virtual void v28C();
    virtual void v290();
    virtual void v294();
    virtual void v298();
    virtual void v29C();
    virtual void v2A0();
    virtual void v2A4();
    virtual void v2A8();
    virtual void v2AC();
    virtual void v2B0();
    virtual void v2B4();
    virtual void v2B8();
    virtual void v2BC();
    virtual void v2C0();
    virtual void v2C4();
    virtual void v2C8();
    virtual void v2CC();
    virtual void v2D0();
    virtual void v2D4();
    virtual void v2D8();
    virtual void v2DC();
    virtual void v2E0();
    virtual void v2E4();
    virtual void v2E8();
    virtual void v2EC();
    virtual void v2F0();
    virtual void v2F4();
    virtual void v2F8();
    virtual void v2FC();
    virtual void v300();
    virtual void v304();
    virtual void v308();
    virtual void v30C();
    virtual void v310();
    virtual void v314();
    virtual void v318();
    virtual void m31C(igU32 type, void* m);
    virtual void v320();
    virtual void v324();
    virtual void v328();
    virtual void v32C();
    virtual void m330(igU32 type, void* m);
};
struct igSpriteList {
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void m88(igS32 i, Vec3f* pos);
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void m9C(igU32 which, igS32 i, void* uv);
};
struct igPool {
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void* mB4(igU32 size);
};

extern "C" void* lbl_802334E4; /* memory pool */
extern "C" igU32 lbl_802399F0[];
extern "C" const igF32 lbl_801E73F8; /* 0.0 */
extern "C" const igF32 lbl_801E73FC; /* 1.0 */
extern "C" const igF32 lbl_801E7430;
extern "C" const igF32 lbl_801E7434;
extern "C" const igF32 lbl_801E7438;
extern "C" void fn_8004B2E0(void* p);
extern "C" void fn_800A6E3C(void* dst, void* src);
extern "C" void fn_800A67F4(void* out, void* a, void* b);
extern "C" void fn_800A7194(void* m, const Vec3f* v);
extern "C" void fn_800A786C(void* out, igF32 l, igF32 r, igF32 b, igF32 t, igF32 n, igF32 f);
extern "C" void fn_800A8ED0(void* m, igF32* l, igF32* r, igF32* b, igF32* t, igF32* n, igF32* f);
extern "C" void fn_800AD8E4(Vec3f* dst, Vec3f* src, void* m);
extern "C" void fn_800AE818(Vec4f* out, Vec3f* v, void* m);
extern "C" void fn_800D5DC4(void* self);

static inline void* poolAlloc(void* pool, igU32 size) {
    return ((igPool*)pool)->mB4(size);
}

static inline void release(void* p) {
    if (p)
        ((igObject*)p)->release();
}

extern "C" igU32 fn_800D52D4(void* self, void* array, igU32* format, igU32 count, void* arg) {
    if (array)
        ((igObject*)array)->addRef();
    release(ARRAY(self));
    ARRAY(self) = array;

    igU32 fmt = *format;
    if (((fmt >> 16) & 0xF) == 0)
        fmt = (fmt & ~0x000F0000u) | 0x00010000;

    igU32 verts = count * 6;
    igU32 bytes = ((igVertexArray*)ARRAY(self))->m54(&fmt, verts, arg, 0);
    void* positions = poolAlloc(lbl_802334E4, count * 12);
    bytes += count * 12;
    FLD(void*, FLD(void*, ARRAY(self), 8), 0x40) = positions;

    igU32 sizeKind = (*format >> 20) & 3;
    if (sizeKind != 0) {
        igU32 old = verts * 4 * sizeKind;
        if (FLD(void*, FLD(void*, ARRAY(self), 8), 0x3C) != 0) {
            fn_8004B2E0(FLD(void*, FLD(void*, ARRAY(self), 8), 0x3C));
            bytes -= old;
            FLD(void*, FLD(void*, ARRAY(self), 8), 0x3C) = 0;
        }
        igU32 size = count * (((*format >> 20) & 3) * 4);
        void* sizes = poolAlloc(FLD(void*, array, 0x18), size);
        bytes += size;
        FLD(void*, FLD(void*, ARRAY(self), 8), 0x3C) = sizes;
    }

    for (igU32 i = 0; i < verts; i++) {
        Vec2f zero;
        zero.x = lbl_801E73F8;
        zero.y = lbl_801E73F8;
        ((igVertexArray*)ARRAY(self))->mBC(0, i, &zero);
    }

    if (((*format >> 16) & 0xF) == 0) {
        for (igU32 i = 0; i < count; i++) {
            Vec2f lo;
            lo.x = lbl_801E73F8;
            lo.y = lbl_801E73F8;
            ((igSpriteList*)self)->m9C(0, i, &lo);
            Vec2f hi;
            hi.x = lbl_801E73FC;
            hi.y = lbl_801E73FC;
            ((igSpriteList*)self)->m9C(1, i, &hi);
        }
    }
    return bytes;
}

extern "C" void fn_800D552C(void* self) {
    FLD(igU8, self, 0x20) = 1;
    void* array = ((igGfx*)GFX(self))->mE8();
    if (array)
        ((igObject*)array)->addRef();
    release(ARRAY(self));
    ARRAY(self) = array;

    ((igGfx*)GFX(self))->m330(1, (igU8*)self + 0x28);
    ((igGfx*)GFX(self))->m31C(1, lbl_802399F0);
    if (FLD(igS32, self, 0x24) == 1) {
        ((igGfx*)GFX(self))->m330(0, (igU8*)self + 0x68);
        fn_800D5DC4(self);
        ((igGfx*)GFX(self))->m31C(0, (igU8*)self + 0xA8);
    } else {
        fn_800A6E3C((igU8*)self + 0xE8, (igU8*)self + 0x28);
    }
}

extern "C" void fn_800D5650(void* self) {
    FLD(igU8, self, 0x20) = 0;
    ((igGfx*)GFX(self))->m31C(1, (igU8*)self + 0x28);
    if (FLD(igS32, self, 0x24) == 1)
        ((igGfx*)GFX(self))->m31C(0, (igU8*)self + 0x68);
    release(ARRAY(self));
    ARRAY(self) = 0;
}

static inline igU32 sizeKindOf(void* self) {
    igU32* format = ((igVertexArray*)ARRAY(self))->m58();
    return (*format >> 20) & 3;
}

/* Position of sprite `index` in the space the quad is built in. */
static inline void spritePos(void* self, igS32 index, Vec3f* pos) {
    if (FLD(igS32, self, 0x24) == 1) {
        ((igSpriteList*)self)->m88(index, pos);
        Vec4f clip;
        fn_800AE818(&clip, pos, (igU8*)self + 0xE8);
        pos->z = -clip.w;
        igF32 inv = lbl_801E73FC / clip.w;
        pos->x = inv * clip.x;
        pos->y = inv * clip.y;
    } else {
        ((igSpriteList*)self)->m88(index, pos);
        fn_800AD8E4(pos, pos, (igU8*)self + 0xE8);
    }
}

static inline void setVertex(void* self, igS32 index, const Vec3f* v) {
    ((igVertexArray*)ARRAY(self))->m68(index, v);
}

/* The two triangles of a quad with half extents (sx, sy) around pos. */
static inline void quad(void* self, igS32 first, const Vec3f* pos, igF32 sx, igF32 sy) {
    Vec3f v;
    v.x = pos->x - sx; v.y = pos->y + sy; v.z = pos->z;
    setVertex(self, first, &v);
    v.x = pos->x - sx; v.y = pos->y - sy; v.z = pos->z;
    setVertex(self, first + 1, &v);
    v.x = pos->x + sx; v.y = pos->y + sy; v.z = pos->z;
    setVertex(self, first + 2, &v);
    v.x = pos->x + sx; v.y = pos->y - sy; v.z = pos->z;
    setVertex(self, first + 3, &v);
    v.x = pos->x + sx; v.y = pos->y + sy; v.z = pos->z;
    setVertex(self, first + 4, &v);
    v.x = pos->x - sx; v.y = pos->y - sy; v.z = pos->z;
    setVertex(self, first + 5, &v);
}

extern "C" void fn_800D56F4(void* self, igS32 count, igS32 start) {
    if (sizeKindOf(self) == 0) {
        /* one size for all sprites, from +0x1C */
        igF32 h = lbl_801E7430 * FLD(igF32, self, 0x1C);
        Vec2f corner[6];
        corner[0].x = -h; corner[0].y = h;
        corner[1].x = -h; corner[1].y = -h;
        corner[2].x = h;  corner[2].y = h;
        corner[3].x = h;  corner[3].y = -h;
        corner[4].x = h;  corner[4].y = h;
        corner[5].x = -h; corner[5].y = -h;
        for (igS32 i = 0; i < count; i++) {
            Vec3f pos;
            spritePos(self, start + i, &pos);
            for (igS32 j = 0; j < 6; j++) {
                Vec3f v;
                v.x = corner[j].x + pos.x;
                v.y = corner[j].y + pos.y;
                v.z = pos.z;
                setVertex(self, (i + start) * 6 + j, &v);
            }
        }
    } else if (sizeKindOf(self) == 1) {
        for (igS32 i = 0; i < count; i++) {
            igF32 size = FLD(igF32*, FLD(void*, ARRAY(self), 8), 0x3C)[start + i];
            Vec3f pos;
            spritePos(self, start + i, &pos);
            quad(self, (i + start) * 6, &pos, size, size);
        }
    } else if (sizeKindOf(self) == 2) {
        for (igS32 i = 0; i < count; i++) {
            Vec2f size = FLD(Vec2f*, FLD(void*, ARRAY(self), 8), 0x3C)[start + i];
            Vec3f pos;
            spritePos(self, start + i, &pos);
            quad(self, (i + start) * 6, &pos, size.x, size.y);
        }
    }
    ((igGfx*)GFX(self))->m10C(3, count << 1, start * 6);
}

/* Rebuilds the screen space projection when the viewport size changed, then
 * combines it with the model view matrix. */
extern "C" void fn_800D5DC4(void* self) {
    igU32 viewport = ((igGfx*)GFX(self))->mBC();
    igS32 width;
    igS32 height;
    ((igGfx*)GFX(self))->mC8(viewport, &width, &height);

    if (FLD(igS32, self, 0x168) != width || FLD(igS32, self, 0x16C) != height) {
        FLD(igS32, self, 0x168) = width;
        FLD(igS32, self, 0x16C) = height;
        igF32 hw = (igF32)width * lbl_801E7430;
        igF32 hh = (igF32)height * lbl_801E7430;
        igF32* f = &FLD(igF32, self, 0x170); /* left right bottom top near far */
        fn_800A8ED0((igU8*)self + 0x68, &f[0], &f[1], &f[2], &f[3], &f[4], &f[5]);
        fn_800A786C((igU8*)self + 0xA8, -hw, hw, -hh, hh, f[4], f[5]);

        igF32* m = &FLD(igF32, self, 0x128);
        igF32 invW = lbl_801E73FC / (f[1] - f[0]);
        m[0] = lbl_801E7434 * f[4] * invW;
        m[4] = lbl_801E73F8;
        m[8] = invW * (f[1] + f[0]);
        m[12] = lbl_801E73F8;
        m[1] = lbl_801E73F8;
        igF32 invH = lbl_801E73FC / (f[3] - f[2]);
        m[5] = lbl_801E7434 * f[4] * invH;
        m[9] = invH * (f[3] + f[2]);
        m[13] = lbl_801E73F8;
        m[2] = lbl_801E73F8;
        m[6] = lbl_801E73F8;
        m[10] = lbl_801E73F8;
        m[14] = lbl_801E7438;
        m[3] = lbl_801E73F8;
        m[7] = lbl_801E73F8;
        m[11] = lbl_801E7438;
        m[15] = lbl_801E73F8;

        Vec3f screen;
        screen.z = lbl_801E73FC;
        screen.x = lbl_801E7430 * (igF32)width;
        screen.y = lbl_801E7430 * (igF32)height;
        fn_800A7194(m, &screen);
    }
    fn_800A67F4((igU8*)self + 0xE8, (igU8*)self + 0x28, (igU8*)self + 0x128);
}

static inline Vec3f* positionOf(void* self, igS32 index) {
    Vec3f* p = FLD(Vec3f*, FLD(void*, ARRAY(self), 8), 0x40);
    return p ? p + index : 0;
}

extern "C" void fn_800D6044(void* self, igS32 index, const Vec3f* v) {
    Vec3f* p = positionOf(self, index);
    p->x = v->x;
    p->y = v->y;
    p->z = v->z;
}

extern "C" void fn_800D6084(void* self, igS32 index, Vec3f* out) {
    Vec3f* p = positionOf(self, index);
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
}

extern "C" void fn_800D60C4(void* self, igS32 index, void* value) {
    for (igS32 j = 0; j < 6; j++)
        ((igVertexArray*)ARRAY(self))->m98(j + index * 6, value);
}

extern "C" void fn_800D6128(void* self, igS32 index, void* value) {
    for (igS32 j = 0; j < 6; j++)
        ((igVertexArray*)ARRAY(self))->m9C(j + index * 6, value);
}

extern "C" void* fn_800D618C(void* self, igS32 index, void* value) {
    return ((igVertexArray*)ARRAY(self))->mA0(index * 6, value);
}

extern "C" void* fn_800D61C0(void* self, igS32 index, void* value) {
    return ((igVertexArray*)ARRAY(self))->mA4(index * 6, value);
}

/* Sets one texture coordinate corner: `which` picks the min or max uv, and the
 * other vertices of the quad take one component of it each. */
extern "C" void fn_800D61F4(void* self, igU32 which, igS32 index, igF32* uv) {
    if (which == 0)
        ((igVertexArray*)ARRAY(self))->mBC(0, index * 6, uv);
    else
        ((igVertexArray*)ARRAY(self))->mBC(0, index * 6 + 3, uv);

    igF32 tmp[2];
    igS32 base = index * 6;
    igS32 k = base + 1;
    ((igVertexArray*)ARRAY(self))->mC0(0, k, tmp);
    tmp[which] = uv[which];
    ((igVertexArray*)ARRAY(self))->mBC(0, k, tmp);
    ((igVertexArray*)ARRAY(self))->mBC(0, base + 5, tmp);
    ((igVertexArray*)ARRAY(self))->mC0(0, k = base + 2, tmp);
    igU32 other = which == 0;
    tmp[other] = uv[other];
    ((igVertexArray*)ARRAY(self))->mBC(0, k, tmp);
    ((igVertexArray*)ARRAY(self))->mBC(0, base + 4, tmp);
}

extern "C" void* fn_800D635C(void* self, igU32 which, igS32 index, void* out) {
    if (which == 0)
        return ((igVertexArray*)ARRAY(self))->mC0(0, index * 6, out);
    return ((igVertexArray*)ARRAY(self))->mC0(0, index * 6 + 3, out);
}

extern "C" void* fn_800D63C0(void* self, igU32 which, igS32 index, void* out) {
    if (which == 0)
        return ((igVertexArray*)ARRAY(self))->mC4(0, index * 6, out);
    return ((igVertexArray*)ARRAY(self))->mC4(0, index * 6 + 3, out);
}

extern "C" void* fn_800D6424(void* self, void* a, void* b) {
    return ((igVertexArray*)ARRAY(self))->mC8(a, b);
}

extern "C" void* fn_800D6454(void* self, igU32 a, const Vec2f* uv) {
    Vec2f local;
    local.x = uv->x;
    local.y = uv->y;
    return ((igVertexArray*)ARRAY(self))->mD0(a, &local);
}
