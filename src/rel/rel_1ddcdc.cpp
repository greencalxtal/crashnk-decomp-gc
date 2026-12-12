// REL unit .text 0x1DDCDC..0x1DE540: emit the rain quad strip, spawn the
// node pool and consume list nodes.
// fn_1_1DDCDC(arg0, arg1): returns 0 when arg1's +0x44 list is empty
// (both links point at +0x44); otherwise flushes arg1 through
// fn_1_1DDF1C, pops an object from arg0+0x48's pool (fn_8012E2EC growth,
// slot74 with arg0+0x64), pushes it onto arg0+0x34's vector at its
// s16-indexed slot, refreshes through fn_801362B8, invokes the tail
// callback, pops and releases the counted object. Returns the
// fn_801362B8 result. fn_1_1DDF1C walks arg0's +0x44 list emitting six
// vertices per node through fn_1_1DE064 into the two fn_800D84A4 buffers
// (fn_1_1E92BC/fn_1_1E92FC), then calls stream slot +0x90 with
// 3, (count/6)*2, 0. fn_1_1DE2B8(arg0, arg1) initialises the node pool
// (floats from arg1, 0x2C nodes linked into the +0x4C list) when
// arg0+0x3C is clear and arg1+4 is set. fn_1_1DE3EC(arg0, arg1, arg2,
// scale) splices the tail nodes and writes a node's position/rotation.
// Type and member names are local placeholders.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Buf {
    u32 f0;   // +0x00
    u32 f4;   // +0x04
    u32 f8;   // +0x08
    u32 fC;   // +0x0C
    void* f10;  // +0x10 base
    s32 f14;  // +0x14 stride
};

struct StreamVt {
    u8 pad00[0x90];
    void (*slot90)(void* self, s32 a, s32 b, s32 c);  // +0x90
};

struct RainObj {
    u8 pad00[0x44];
    void* head44;     // +0x44 (list links live in the nodes)
    u8 pad48[0x54 - 0x48];
    void* stream54;   // +0x54
};

struct RainNode {
    RainNode* next0;  // +0x00
    void* prev4;      // +0x04
    f32 f8;           // +0x08
    f32 fC;           // +0x0C
    f32 f10;          // +0x10
    f32 f14;          // +0x14
    f32 f18;          // +0x18
    f32 f1C;          // +0x1C
    f32 f20;          // +0x20
    u8 byte24;        // +0x24
    u8 pad25[3];
    f32 f28;          // +0x28
};

struct Pool48 {
    u8 pad00[8];
    s32 cap8;         // +0x08
    u8 pad0C[4];
    void** items10;   // +0x10
    s32 count14;      // +0x14
};

struct SpawnObj {
    void** vt;
    u32 rc;
    s16 f8;           // +0x08
    s16 fA;           // +0x0A
};
struct SpawnVt {
    u8 pad00[0x74];
    void (*slot74)(void* self, void* arg);  // +0x74
};

struct HolderTable {
    u8 pad00[0x10];
    void** items;     // +0x10
};

struct Vec {
    u8 pad00[8];
    s32 count;        // +0x08
    s32 cap;          // +0x0C
    void** items;     // +0x10
    u8 pad14[8];
    u32 (*cb1C)(void* a, void* b);  // +0x1C
};

struct Holder34 {
    u8 pad00[0x10];
    HolderTable* table10;  // +0x10
    u8 pad14[0x30 - 0x14];
    void* field30;    // +0x30
    u8 pad34[0x44 - 0x34];
    s32* array44;     // +0x44
};

struct ObjDD {
    u8 pad00[0x34];
    Holder34* holder34;  // +0x34
    u8 pad38[0x48 - 0x38];
    Pool48* pool48;   // +0x48
    u8 pad4C[0x64 - 0x4C];
    u32 field64[4];   // +0x64 (passed by address to slot74)
};

struct Arg1DD {
    u8 pad00[0x44];
    void* f44;        // +0x44
    void* f48;        // +0x48
};

struct PoolObj {
    u8 pad00[0x20];
    f32 f20;          // +0x20
    f32 f24;          // +0x24
    f32 f28;          // +0x28
    f32 f2C;          // +0x2C
    f32 f30;          // +0x30
    f32 f34;          // +0x34
    f32 f38;          // +0x38
    u32 f3C;          // +0x3C
    RainNode* nodes;  // +0x40
    RainNode* head44; // +0x44
    RainNode* f48;    // +0x48
    RainNode* tail4C; // +0x4C
    RainNode* f50;    // +0x50
    u8 pad54[4];
    f32 f58;          // +0x58
};

struct Src2B8 {
    f32 f0raw;        // +0x00 (nonzero test drives fn_80112E94)
    u32 f4;           // +0x04
    f32 f8;           // +0x08
    f32 fC;           // +0x0C
    f32 f10;          // +0x10
    f32 f14;          // +0x14
    f32 f18;          // +0x18
    f32 f1C;          // +0x1C
    f32 f20;          // +0x20
};

struct Vec3 {
    f32 x, y, z;
};

struct Vec2 {
    f32 x, y;
};

extern "C" {
void fn_800590E4(void* p);
void fn_8012E2EC(void* pool, void* fn);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800F7BCC(void* holder, void* vec, s32 idx);
s32 fn_801362B8(void* a, void* b);
void fn_800D84A4(Buf* buf);
void fn_1_1E92BC(void* stream, Buf* buf, s32 arg);
void fn_1_1E92FC(void* stream, Buf* buf, s32 arg);
void* fn_8005A648(u32 size);
void fn_1_1DDA18(void* a, void* b);
void fn_80112E94(void* a);
extern void fn_80093924();
extern s32 lbl_1_bss_58960;
extern f32 lbl_1_rodata_17318;
extern f32 lbl_1_rodata_1731C;
extern f32 lbl_1_rodata_17320;
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

extern "C" void fn_1_1DDF1C(RainObj* arg0, void* arg1);
extern "C" void fn_1_1DE064(s32 unused, RainNode* node, s32* count, f32** posPtr,
                            s32 posStride, u32** colorPtr, s32 colorStride);

extern "C" s32 fn_1_1DDCDC(ObjDD* arg0, Arg1DD* arg1) {
    void* self44 = (char*)arg1 + 0x44;
    if (arg1->f48 == self44 && arg1->f44 == self44)
        return 0;
    fn_1_1DDF1C((RainObj*)arg1, arg0);
    Pool48* pool = arg0->pool48;
    Rt* spC = 0;
    if (pool->count14 >= pool->cap8)
        fn_8012E2EC(pool, (void*)&fn_80093924);
    s32 idx = pool->count14;
    pool->count14 = idx + 1;
    SpawnObj* obj = (SpawnObj*)pool->items10[idx];
    keepRef((Rt*)obj);
    releaseRef(spC);
    spC = (Rt*)obj;
    ((SpawnVt*)obj->vt)->slot74(obj, arg0->field64);
    Holder34* holder = arg0->holder34;
    s32 slot = ((SpawnObj*)spC)->fA + holder->array44[((SpawnObj*)spC)->f8];
    Vec* vec = (Vec*)holder->table10->items[slot];
    s32 count = vec->count;
    if (count < vec->cap) {
        vec->count = count + 1;
    } else {
        fn_800282F4(vec, count + 1, 4);
    }
    vec->items[count] = spC;
    fn_800F7BCC(holder, vec, slot);
    s32 result = fn_801362B8(arg0, arg1);
    s32 slot2 = ((SpawnObj*)spC)->fA + holder->array44[((SpawnObj*)spC)->f8];
    Vec* vec2 = (Vec*)holder->table10->items[slot2];
    if (vec2->cb1C != 0)
        vec2->cb1C(vec2->items[vec2->count - 1], holder->field30);
    vec2->count = vec2->count - 1;
    fn_800F7BCC(holder, vec2, slot2);
    releaseRef(spC);
    return result;
}


extern "C" void fn_1_1DDF1C(RainObj* arg0, void* arg1);
extern "C" void fn_1_1DDF1C(RainObj* arg0, void* arg1) {
    (void)arg1;
    Buf buf30;
    Buf buf14;
    fn_800D84A4(&buf30);
    fn_800D84A4(&buf14);
    void* stream = arg0->stream54;
    u32 strideVal = *(u32*)((char*)*(void**)((char*)stream + lbl_1_bss_58960 * 4 + 0x34) + 0xC);
    buf30.f4 = 2;
    buf30.f0 = 0;
    buf30.f8 = 0;
    buf30.fC = strideVal;
    buf14.f0 = 0;
    buf14.f4 = 0;
    buf14.f8 = 0;
    buf14.fC = strideVal;
    fn_1_1E92BC(stream, &buf30, 1);
    fn_1_1E92BC(stream, &buf14, 1);
    s32 count = 0;
    f32* posPtr = (f32*)buf14.f10;
    u32* colorPtr = (u32*)buf30.f10;
    s32 posStride = buf14.f14;
    s32 colorStride = buf30.f14;
    RainNode* node = (RainNode*)arg0->head44;
    void* headAddr = (char*)arg0 + 0x44;
    while (node != (RainNode*)headAddr) {
        fn_1_1DE064(0, node, &count, &posPtr, posStride, &colorPtr, colorStride);
        node = node->next0;
    }
    fn_1_1E92FC(stream, &buf30, 0);
    fn_1_1E92FC(stream, &buf14, 0);
    ((StreamVt*)((void**)stream)[0])->slot90(stream, 3, (count / 6) * 2, 0);
}


extern "C" void fn_1_1DE064(s32 unused, RainNode* node, s32* count, f32** posPtr,
                            s32 posStride, u32** colorPtr, s32 colorStride) {
    (void)unused;
    s32 alpha = (s32)(lbl_1_rodata_17320 * node->f14);
    if (alpha >= 0xFF)
        alpha = 0xFF;
    u32 color = ((u32)alpha << 24) | 0xFF0000 | 0xFFFF;
    f32 a = node->f18 * node->f20;
    f32 b = node->f18 * node->f1C;
    f32 xm1 = -a + b;
    f32 ym1 = -a - b;
    f32 xm2 = a - b;
    f32 yp = a + b;
    f32 x = node->f8;
    f32 y = node->fC;
    f32 z = node->f10;
    f32* p = *posPtr;
    p[0] = x + xm1;
    p[1] = y + ym1;
    p[2] = z;
    *posPtr = (f32*)((char*)p + posStride);
    **colorPtr = color;
    *colorPtr = (u32*)((char*)*colorPtr + colorStride);
    p = *posPtr;
    p[0] = x + ym1;
    p[1] = y + xm2;
    p[2] = z;
    *posPtr = (f32*)((char*)p + posStride);
    **colorPtr = color;
    *colorPtr = (u32*)((char*)*colorPtr + colorStride);
    p = *posPtr;
    p[0] = x + xm2;
    p[1] = y + yp;
    p[2] = z;
    *posPtr = (f32*)((char*)p + posStride);
    **colorPtr = color;
    *colorPtr = (u32*)((char*)*colorPtr + colorStride);
    p = *posPtr;
    p[0] = x + xm2;
    p[1] = y + yp;
    p[2] = z;
    *posPtr = (f32*)((char*)p + posStride);
    **colorPtr = color;
    *colorPtr = (u32*)((char*)*colorPtr + colorStride);
    p = *posPtr;
    p[0] = x + yp;
    p[1] = y + xm1;
    p[2] = z;
    *posPtr = (f32*)((char*)p + posStride);
    **colorPtr = color;
    *colorPtr = (u32*)((char*)*colorPtr + colorStride);
    p = *posPtr;
    p[0] = x + xm1;
    p[1] = y + ym1;
    p[2] = z;
    *posPtr = (f32*)((char*)p + posStride);
    **colorPtr = color;
    *colorPtr = (u32*)((char*)*colorPtr + colorStride);
    *count = *count + 6;
}


extern "C" s32 fn_1_1DE2B8(PoolObj* arg0, Src2B8* arg1) {
    if (arg0->f3C != 0 || arg1->f4 == 0)
        return 0;
    arg0->f3C = arg1->f4;
    arg0->f20 = arg1->f8;
    arg0->f24 = arg1->fC;
    arg0->f30 = arg1->f10;
    arg0->f34 = arg1->f14;
    arg0->f28 = arg1->f18;
    arg0->f2C = arg1->f1C;
    arg0->f38 = arg1->f20;
    arg0->nodes = (RainNode*)fn_8005A648(arg0->f3C * 0x2C);
    arg0->head44 = (RainNode*)((char*)arg0 + 0x44);
    arg0->f48 = arg0->head44;
    arg0->tail4C = (RainNode*)((char*)arg0 + 0x4C);
    arg0->f50 = arg0->tail4C;
    for (u32 i = 0; i < arg0->f3C; i++) {
        RainNode* n = (RainNode*)((char*)arg0->nodes + i * 0x2C);
        n->next0 = 0;
        n->prev4 = 0;
        n->next0 = arg0->tail4C;
        n->prev4 = (RainNode**)((char*)arg0 + 0x4C);
        arg0->tail4C->prev4 = n;
        arg0->tail4C = n;
    }
    fn_1_1DDA18(arg0, arg1);
    if (*(s32*)arg1 != 0)
        fn_80112E94(arg0);
    return 1;
}


extern "C" s32 fn_1_1DE3EC(PoolObj* arg0, Vec2* arg1, Vec3* arg2, f32 scale) {
    if (arg0->f58 > 0.0f)
        return 1;
    arg0->f58 = arg0->f38;
    void* tailAddr = (char*)arg0 + 0x4C;
    if (arg0->f50 == (RainNode*)tailAddr && arg0->tail4C == (RainNode*)tailAddr) {
        RainNode* n = arg0->f48;
        *(RainNode**)n->prev4 = n->next0;
        n->next0->prev4 = n->prev4;
        n->next0 = 0;
        n->prev4 = 0;
        n->next0 = arg0->tail4C;
        n->prev4 = (void*)((char*)arg0 + 0x4C);
        arg0->tail4C->prev4 = n;
        arg0->tail4C = n;
    }
    RainNode* n = arg0->f50;
    *(RainNode**)n->prev4 = n->next0;
    n->next0->prev4 = n->prev4;
    n->next0 = 0;
    n->prev4 = 0;
    n->next0 = arg0->head44;
    n->prev4 = (void*)((char*)arg0 + 0x44);
    arg0->head44->prev4 = n;
    arg0->head44 = n;
    n->f8 = arg2->x;
    n->fC = arg2->y;
    n->f10 = arg2->z;
    n->f28 = arg0->f34 * scale;
    n->f14 = arg0->f30;
    n->f18 = arg0->f20;
    n->byte24 = 1;
    n->f20 = lbl_1_rodata_1731C * arg1->x + lbl_1_rodata_17318 * arg1->y;
    n->f1C = lbl_1_rodata_1731C * arg1->y - lbl_1_rodata_17318 * arg1->x;
    return 1;
}

