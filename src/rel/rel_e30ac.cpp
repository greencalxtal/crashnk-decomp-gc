// REL unit .text 0xE30AC..0xE3764 (weapons/effects: particle buffer flush and
// particle spawn, whole auto unit tu_0e30ac; both functions are on the race
// hot list of docs/CENSUS.md).
//
// fn_1_E30AC: flush of the effect buffer. The fade limit is
// (manager->+4->+8 * 0xFF) / 0xFA; three 0x18-byte buffer descriptors are
// prepared (fn_800D84A4 then the four leading words: {0,2,0,0x108},
// {0,0,0,0x108}, {0,3,0,0x108}), registered through vtable 0x60, the first
// buffer's byte lanes are faded by the limit, then for each of the 8 blocks
// (0xD4 stride) and each of the 4 elements with a count >= 2 the element's
// position/velocity/rotation/scale vectors are written into the vertex buffer
// at the current cursor, four -1 words go into the index buffer, the table
// row at lbl_1_rodata_15858 + block->+4 * 0x20 is copied into the third
// buffer, and the cursor advances by 4 (wrapping at 0x108). Finally the three
// buffers are flushed through vtable 0x64.
//
// fn_1_E3420: spawns the item at +0x74 (when its length is non-zero and the
// manager is ready) into block index: stores the value at +4, copies
// position/rotation/scale into the +0x48/+0xA8 arrays, builds the direction
// vector from fn_1_59F14(item)->+0x20.. and a table vector, normalises it,
// scales it, and for each of the 4 elements (the first two skipped while
// item->+8->+0x37 is set) bumps the count, writes the table vector, transforms
// it through fn_800A8D9C and splits it between the position and the +0x78
// vectors. A value of -1 clears the four counts of the block.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0e30ac.s. Every call's arguments were
// traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct BufE30 {
    u32 f0;   // 0x00
    u32 f4;   // 0x04
    u32 f8;   // 0x08
    u32 fC;   // 0x0C
    u32 f10;  // 0x10 base
    u32 f14;  // 0x14 stride
    u32 f18;  // 0x18 fn_800D84A4 clears 0x1C bytes
};

struct BlkE30 {
    u8 pad0[4];
    u32 f4;      // 0x04
    u32 cnt[4];  // 0x08
    f32 pos[4][3];  // 0x18
    f32 vel[4][3];  // 0x48
    f32 rot[4][3];  // 0x78
    f32 scl[4][3];  // 0xA8
};

struct SelfE30 {
    u8 blocks[0x6A8];  // 8 overlapping BlkE30 views, 0xD4 apart
    void* f6A8;     // 0x6A8 render manager
    u32 f6AC;       // 0x6AC cursor
};

struct ItemE30 {
    u8 pad0[8];
    void* f8;       // 0x08
    u8 padC[0x74 - 0xC];
    f32 x, y, z;    // 0x74
};

struct RetE30 {
    u8 pad0[0x20];
    f32 f20;  // 0x20
    f32 f24;  // 0x24
    f32 f28;  // 0x28
};

struct VecE30 {
    f32 x, y, z;
};

extern "C" {

#include "fake_tgmath.h"

extern void* lbl_1_bss_84C0;
extern char lbl_1_rodata_15858[];
extern const f32 lbl_1_rodata_158B8[9];
extern const f32 lbl_1_rodata_158E8;
extern const f32 lbl_1_rodata_158EC;
extern const f32 lbl_1_rodata_15900;
extern const f32 lbl_1_rodata_15904;

void fn_800D84A4(BufE30* buf);
void fn_800AD76C(VecE30* out, VecE30* in);
void fn_800A8D9C(void* m, void* a, void* b, int c);
void* fn_1_59F14(void* self);

void fn_1_E30AC(SelfE30* self) {
    BufE30 a;
    BufE30 b;
    BufE30 c;
    u32 limit;
    u32* p;
    u32 stride;
    int i;
    int j;
    int k;

    limit = (*(u32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 4) + 8) * 0xFF) / 0xFA;

    fn_800D84A4(&a);
    a.f0 = 0;
    a.f4 = 2;
    a.f8 = 0;
    a.fC = 0x108;
    fn_800D84A4(&b);
    b.f0 = 0;
    b.f4 = 0;
    b.f8 = 0;
    b.fC = 0x108;
    fn_800D84A4(&c);
    c.f0 = 0;
    c.f4 = 3;
    c.f8 = 0;
    c.fC = 0x108;

    (*(void (**)(void*, void*, int))(*(char**)self->f6A8 + 0x60))(
        self->f6A8, &a, 0);
    (*(void (**)(void*, void*, int))(*(char**)self->f6A8 + 0x60))(
        self->f6A8, &b, 0);
    (*(void (**)(void*, void*, int))(*(char**)self->f6A8 + 0x60))(
        self->f6A8, &c, 0);

    p = (u32*)a.f10;
    stride = a.f14;
    for (i = 0; i < 0x108; i++) {
        u32 w = *p;
        u32 byte = w & 0xFF;
        w &= 0xFFFFFF00;
        *p = w;
        if (byte > limit) {
            *p = w | (byte - limit);
        }
        p = (u32*)((u8*)p + stride);
    }

    for (i = 0; i < 8; i++) {
        BlkE30* blk = (BlkE30*)(self->blocks + i * 0xD4);
        for (j = 0; j < 4; j++) {
            char* el;
            char* vp;
            char* ip;
            char* cp;
            char* tp;
            u32 n;

            if (blk->cnt[j] < 2) {
                continue;
            }
            el = (char*)blk + j * 0xC;
            vp = (char*)b.f10 + b.f14 * self->f6AC;
            *(f32*)(vp + 0) = *(f32*)(el + 0x48);
            *(f32*)(vp + 4) = *(f32*)(el + 0x4C);
            *(f32*)(vp + 8) = *(f32*)(el + 0x50);
            vp += b.f14;
            *(f32*)(vp + 0) = *(f32*)(el + 0x18);
            *(f32*)(vp + 4) = *(f32*)(el + 0x1C);
            *(f32*)(vp + 8) = *(f32*)(el + 0x20);
            vp += b.f14;
            *(f32*)(vp + 0) = *(f32*)(el + 0xA8);
            *(f32*)(vp + 4) = *(f32*)(el + 0xAC);
            *(f32*)(vp + 8) = *(f32*)(el + 0xB0);
            vp += b.f14;
            *(f32*)(vp + 0) = *(f32*)(el + 0x78);
            *(f32*)(vp + 4) = *(f32*)(el + 0x7C);
            *(f32*)(vp + 8) = *(f32*)(el + 0x80);

            ip = (char*)a.f10 + a.f14 * self->f6AC;
            *(u32*)(ip) = 0xFFFFFFFF;
            ip += a.f14;
            *(u32*)(ip) = 0xFFFFFFFF;
            ip += a.f14;
            *(u32*)(ip) = 0xFFFFFFFF;
            ip += a.f14;
            *(u32*)(ip) = 0xFFFFFFFF;

            n = blk->f4;
            tp = lbl_1_rodata_15858 + n * 0x20;
            cp = (char*)c.f10 + c.f14 * self->f6AC;
            for (k = 0; k < 4; k++) {
                *(f32*)(cp + 0) = *(f32*)(tp + k * 8 + 0);
                *(f32*)(cp + 4) = *(f32*)(tp + k * 8 + 4);
                cp += c.f14;
            }

            self->f6AC += 4;
            if (self->f6AC >= 0x108) {
                self->f6AC = 0;
            }
        }
    }

    (*(void (**)(void*, void*, int))(*(char**)self->f6A8 + 0x64))(
        self->f6A8, &a, 0);
    (*(void (**)(void*, void*, int))(*(char**)self->f6A8 + 0x64))(
        self->f6A8, &b, 0);
    (*(void (**)(void*, void*, int))(*(char**)self->f6A8 + 0x64))(
        self->f6A8, &c, 0);
}

void fn_1_E3420(SelfE30* self, int index, ItemE30* item, s32 value) {
    BlkE30* blk;
    VecE30 dir;
    VecE30 tmp;
    VecE30 axis;
    RetE30* m;
    f32 len;
    f32 inv;
    f32 scale;
    int i;

    if (value == -1) {
        blk = (BlkE30*)((char*)self + index * 0xD4);
        blk->cnt[0] = 0;
        blk->cnt[1] = 0;
        blk->cnt[2] = 0;
        blk->cnt[3] = 0;
        return;
    }
    len = item->x * item->x + item->y * item->y + item->z * item->z;
    if (len <= lbl_1_rodata_158E8) {
        blk = (BlkE30*)((char*)self + index * 0xD4);
        blk->cnt[0] = 0;
        blk->cnt[1] = 0;
        blk->cnt[2] = 0;
        blk->cnt[3] = 0;
        return;
    }
    if (*(u32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 4) + 8) == 0) {
        blk = (BlkE30*)((char*)self + index * 0xD4);
        blk->cnt[0] = 0;
        blk->cnt[1] = 0;
        blk->cnt[2] = 0;
        blk->cnt[3] = 0;
        return;
    }

    blk = (BlkE30*)((char*)self + index * 0xD4);
    blk->f4 = value;
    for (i = 0; i < 4; i++) {
        blk->vel[i][0] = blk->pos[i][0];
        blk->vel[i][1] = blk->pos[i][1];
        blk->vel[i][2] = blk->pos[i][2];
        blk->scl[i][0] = blk->rot[i][0];
        blk->scl[i][1] = blk->rot[i][1];
        blk->scl[i][2] = blk->rot[i][2];
    }

    dir.x = item->x;
    dir.y = item->y;
    dir.z = item->z;
    tmp = dir;
    m = (RetE30*)fn_1_59F14(item);
    axis.x = m->f20;
    axis.y = m->f24;
    axis.z = m->f28;
    fn_800AD76C(&tmp, &axis);

    len = tmp.x * tmp.x + tmp.y * tmp.y + tmp.z * tmp.z;
    if (len > lbl_1_rodata_158EC) {
        inv = 1.0f / sqrtf(len);
    } else {
        inv = len;
    }
    scale = lbl_1_rodata_15900 / inv;
    tmp.x *= scale;
    tmp.y *= scale;
    tmp.z *= scale;
    tmp.x *= lbl_1_rodata_15904;
    tmp.y *= lbl_1_rodata_15904;
    tmp.z *= lbl_1_rodata_15904;

    for (i = 0; i < 4; i++) {
        f32* p = blk->pos[i];
        void* mv;

        if (i < 2 && *(u8*)((char*)item->f8 + 0x37) != 0) {
            continue;
        }
        blk->cnt[i]++;
        p[0] = lbl_1_rodata_158B8[i * 3 + 0];
        p[1] = lbl_1_rodata_158B8[i * 3 + 1];
        p[2] = lbl_1_rodata_158B8[i * 3 + 2];
        mv = fn_1_59F14(item);
        fn_800A8D9C(mv, p, p, 1);
        blk->rot[i][0] = p[0];
        blk->rot[i][1] = p[1];
        blk->rot[i][2] = p[2];
        p[0] -= tmp.x;
        p[1] -= tmp.y;
        p[2] -= tmp.z;
        blk->rot[i][0] += tmp.x;
        blk->rot[i][1] += tmp.y;
        blk->rot[i][2] += tmp.z;
    }
}

}  // extern "C"
