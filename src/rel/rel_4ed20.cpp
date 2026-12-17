// REL unit .text 0x4ED20..0x4EDD8: minimum squared distance from a point
// to the four objects in the 0x14-stride array at +0x20, plus the array
// element accessor for field +0x28 of that array.
//
// fn_1_4ED20 reads the pointer at element+0, follows the pointer at
// +8 of the pointed-to object, and takes the vector at +0xC/+0x10/+0x14
// of that object. The running minimum starts at the retail rodata float
// lbl_1_rodata_145A4 (FLT_MAX). Field offsets are from the disassembly.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same 42 instructions as
// retail, but GC/2.7 rotates the FP register allocation for pos/differences
// and schedules the prologue differently. fn_1_4EDC8 matches exactly.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define P(p, off) ((void*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Obj {
    u8 pad0[0xC];
    Vec3 pos;    // 0x0C
    Vec3 getPos() const { Vec3 r(pos); return r; }
};

extern "C" f32 lbl_1_rodata_145A4;

extern "C" f32 fn_1_4ED20(void* self, Vec3* pos) {
    f32 best = lbl_1_rodata_145A4;
    int i;

    for (i = 0; i < 4; i++) {
        void* slot = *(void**)P(self, i * 0x14 + 0x20);
        if (slot != 0) {
            Obj* obj = *(Obj**)P(slot, 8);
            const Vec3& p = obj->getPos();
            f32 dx = pos->x - p.x;
            f32 dy = pos->y - p.y;
            f32 dz = pos->z - p.z;
            f32 dx2 = dx * dx;
            f32 dy2 = dy * dy;
            f32 dz2 = dz * dz;
            f32 dist = dz2 + (dx2 + dy2);
            if (dist < best) {
                best = dist;
            }
        }
    }
    return best;
}

struct Elem {
    u8 pad0[8];
    u32 field8;    // 0x8
    u8 padC[8];
};

extern "C" u32 fn_1_4EDC8(char* self, int index) {
    return ((Elem*)(self + 0x20))[index].field8;
}
