// REL unit .text 0x1F9380..0x1F96FC.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Emits one six-vertex quad (two triangles) for a scene entry: the entry's
// payload (at entry+0xC) gives the alpha (clamped 0..255 into the colour word
// at +0x30, byte-swapped), a sin/cos pair (fn_1_13A57C at +0x20), two radii
// (+0x18/+0x1C) and two table indices (+0x28/+0x2C); the table entry
// (arg0+0x34 + (+0x08 << 5), 0x20 bytes of floats) gives the per-vertex UVs.
// Positions are written to the vertex cursor (arg5, stride arg6), colours to
// arg3 (stride arg4) and UVs to arg7 (stride arg8). Names are local
// placeholders: only offsets, call targets and the vertex order are verified
// from retail.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern "C" void fn_1_13A57C(f32* outSin, f32* outCos, f32 angle);

struct Vec2 {
    f32 x;  // 0x00
    f32 y;  // 0x04
};

struct Vec3 {
    f32 x;  // 0x00
    f32 y;  // 0x04
    f32 z;  // 0x08
};

struct Payload {
    u8 pad00[8];
    s32 f08;   // 0x08
    u8 pad0C[0xC];
    f32 f18;   // 0x18
    f32 f1C;   // 0x1C
    f32 f20;   // 0x20
    f32 f24;   // 0x24
    f32 f28;   // 0x28
    f32 f2C;   // 0x2C
    u32 f30;   // 0x30
};

struct TableEntry {
    f32 f00;  // 0x00
    f32 f04;  // 0x04
    f32 f08;  // 0x08
    f32 f0C;  // 0x0C
    f32 f10;  // 0x10
    f32 f14;  // 0x14
    f32 f18;  // 0x18
    f32 f1C;  // 0x1C
};

struct Arg0 {
    u8 pad00[0x34];
    TableEntry* f34;  // 0x34
};

struct Entry {
    Vec3 pos;        // 0x00
    Payload* payload;  // 0x0C
};

extern const f32 lbl_1_rodata_174D4;  // 255.0

static inline u32 bswap32(u32 value) {
#ifdef PORT
    return value;  // little-endian host: the bytes are already in vertex-colour order
#else
    return ((value >> 24) & 0xFF) | ((value >> 8) & 0xFF00) |
           ((value << 8) & 0xFF0000) | (value << 24);
#endif
}

extern "C" void fn_1_1F9380(Arg0* arg0, Entry* entry, u32* count,
                            u32** colors, s32 colorStride, Vec3** verts,
                            s32 vertStride, Vec2** norms, s32 normStride) {
    Payload* payload = entry->payload;
    TableEntry* table = &arg0->f34[payload->f08];

    s32 alpha = (s32)(lbl_1_rodata_174D4 * payload->f24);
    if (alpha >= 0xFF) {
        alpha = 0xFF;
    }
    alpha &= (s32)(-alpha & ~alpha) >> 31;
    u32 color = bswap32((payload->f30 & ~0xFF000000u) | ((u32)alpha << 24));

    f32 sinA;
    f32 cosA;
    fn_1_13A57C(&sinA, &cosA, payload->f20);

    f32 r0 = payload->f18;
    f32 r1 = payload->f1C;
    f32 a = r0 * cosA;
    f32 b = r0 * sinA;
    f32 c = r1 * sinA;
    f32 d = r1 * cosA;
    f32 na = -a;
    f32 nd = -d;
    f32 cx = entry->pos.x + r0 * payload->f28;
    f32 cy = entry->pos.y + r1 * payload->f2C;
    f32 z = entry->pos.z;

    f32 p0 = cx + (na + c);
    f32 p1 = cy + (nd - b);
    f32 q0 = cx + (a - c);
    f32 q1 = cy + (d + b);
    f32 s0 = cx + (na - c);
    f32 s1 = cy + (nd + b);
    f32 t0 = cx + (a + c);
    f32 t1 = cy + (d - b);

    (*verts)->x = p0;
    (*verts)->y = p1;
    (*verts)->z = z;
    *verts = (Vec3*)((u8*)*verts + vertStride);

    **colors = color;
    *colors = (u32*)((u8*)*colors + colorStride);

    (*norms)->x = table->f00;
    (*norms)->y = table->f04;
    *norms = (Vec2*)((u8*)*norms + normStride);

    (*verts)->x = s0;
    (*verts)->y = s1;
    (*verts)->z = z;
    *verts = (Vec3*)((u8*)*verts + vertStride);

    **colors = color;
    *colors = (u32*)((u8*)*colors + colorStride);

    (*norms)->x = table->f18;
    (*norms)->y = table->f1C;
    *norms = (Vec2*)((u8*)*norms + normStride);

    (*verts)->x = q0;
    (*verts)->y = q1;
    (*verts)->z = z;
    *verts = (Vec3*)((u8*)*verts + vertStride);

    **colors = color;
    *colors = (u32*)((u8*)*colors + colorStride);

    (*norms)->x = table->f10;
    (*norms)->y = table->f14;
    *norms = (Vec2*)((u8*)*norms + normStride);

    (*verts)->x = q0;
    (*verts)->y = q1;
    (*verts)->z = z;
    *verts = (Vec3*)((u8*)*verts + vertStride);

    **colors = color;
    *colors = (u32*)((u8*)*colors + colorStride);

    (*norms)->x = table->f10;
    (*norms)->y = table->f14;
    *norms = (Vec2*)((u8*)*norms + normStride);

    (*verts)->x = t0;
    (*verts)->y = t1;
    (*verts)->z = z;
    *verts = (Vec3*)((u8*)*verts + vertStride);

    **colors = color;
    *colors = (u32*)((u8*)*colors + colorStride);

    (*norms)->x = table->f08;
    (*norms)->y = table->f0C;
    *norms = (Vec2*)((u8*)*norms + normStride);

    (*verts)->x = p0;
    (*verts)->y = p1;
    (*verts)->z = z;

    **colors = color;
    *colors = (u32*)((u8*)*colors + colorStride);

    (*norms)->x = table->f00;
    (*norms)->y = table->f04;

    *verts = (Vec3*)((u8*)*verts + vertStride);
    *norms = (Vec2*)((u8*)*norms + normStride);
    *count += 6;
}
