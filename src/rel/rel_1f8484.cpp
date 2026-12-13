// REL unit .text 0x1F8484..0x1F8FB8: byte-swap rebuild + cache
// refresh (fn_1_1F8484), teardown (fn_1_1F8B60) and the cache
// rebuild (fn_1_1F8C4C). Verified against the retail disassembly
// (fn_8005A814 takes (arg0, ptr) in both branches; the flag word
// built on the stack is 0x10004 in both fn_1_1F8C4C branches).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt { void** vt; u32 rc; };

struct List {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    s32 count8;       // +0x08
    s32 capC;         // +0x0C
    void** items10;   // +0x10
};

struct Chunk {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    u32 count8;       // +0x08
    void* arrC;       // +0x0C
};

struct Entry {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    u8 pad08[0x0C - 8];
};

struct Cache {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    u8 pad08[4];      // +0x08
    Rt* fC;           // +0x0C
};

struct Vt58 {
    u8 pad000[0x58];
    u32* (*slot58)(void* self);                  // +0x58
};

struct Vt64 {
    u8 pad000[0x64];
    void (*slot64)(void* self, s32 a, s32 b);    // +0x64
};

struct Vt48 {
    u8 pad000[0x44];
    void (*slot44)(void* self, void* a);         // +0x44
    void (*slot48)(void* self, void* a);         // +0x48
};

struct Vt54 {
    u8 pad000[0x54];
    void (*slot54)(void* self, s32* flag, s32 n, s32 a, s32 b); // +0x54
};

struct Vt68 {
    u8 pad000[0x68];
    void (*slot68)(void* self, s32 idx, f32* vec);     // +0x68
    u8 pad6C[0x90 - 0x6C];
    void (*slot90)(void* self, s32 a, s32 b, s32 c);   // +0x90
    u8 pad94[0x98 - 0x94];
    void (*slot98)(void* self, s32 idx, s32 v);        // +0x98
    u8 pad9C[0xBC - 0x9C];
    void (*slotBC)(void* self, s32 a, s32 idx, f32* vec); // +0xBC
    u8 padC0[0xDC - 0xC0];
    void (*slotDC)(void* self, s32* flag, s32 n, s32 a, s32 b); // +0xDC
};

struct Self {
    void** vt;        // +0x00
    u8 pad04[0x20 - 4];
    List* f20;        // +0x20
    u8 pad24[0x2C - 0x24];
    u32 f2C;          // +0x2C
    u32 count30;      // +0x30
    u8* arr34;        // +0x34
    List* f38;        // +0x38
    u32 f3C;          // +0x3C
    Rt* f40;          // +0x40
    u8 pad44[4];      // +0x44
    u32 f48;          // +0x48
    u8 pad4C[4];      // +0x4C
    u8* f50;          // +0x50
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A648(void* self, u32 size);
void fn_8005A814(void* self, void* ptr);
void fn_8005B9F8(void* list, void* item);
void* fn_8005A8B4(void* self);
void* fn_8009001C(void* pool);
void* fn_800DE390(void* pool);
void fn_800DE3D0();
void fn_80112FA0(void* arg0);
void fn_8011CE18(void* arg0, u8 arg1);
s32 fn_1_1F8C4C(Self* arg0);
extern void* lbl_8023ADA8;
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void keepRef(Rt* o) {
    if (o) o->rc = o->rc + 1;
}

static inline void rev4(u8* p) {
    u8 t0 = p[0];
    u8 t1 = p[1];
    u8 t2 = p[2];
    u8 t3 = p[3];
    p[0] = t3;
    p[1] = t2;
    p[2] = t1;
    p[3] = t0;
}

static inline void revGroups(u8* base, s32 nGroups) {
    for (s32 g = 0; g < nGroups; g++)
        rev4(base + g * 4);
}

extern "C" void fn_1_1F8484(Self* arg0, u8 arg1) {
    if (arg1 == 0) {
        arg0->f3C = 0;
    } else {
        for (u32 i = 0; i < arg0->count30; i++)
            revGroups(arg0->arr34 + i * 0x20, 8);
        for (s32 ci = 0; ci < arg0->f38->count8; ci++) {
            Chunk* chunk = (Chunk*)arg0->f38->items10[ci];
            for (u32 ei = 0; ei < chunk->count8; ei++)
                revGroups((u8*)chunk->arrC + ei * 0x34 + 8, 11);
        }
        arg0->f50 = (u8*)fn_8005A648(arg0, arg0->f2C * 0x10);
    }
    arg0->f48 = 0x3E8;
    fn_8011CE18(arg0, arg1);
    ((Vt64*)arg0->vt)->slot64(arg0, 0x40, 1);
    List* list = arg0->f20;
    if (list->count8 > 0) {
        Chunk* first = (Chunk*)list->items10[0];
        Rt* entry = (Rt*)first->arrC;
        u32 flags = *(u32*)((Vt58*)entry->vt)->slot58(entry);
        if (((flags & 1) == 0) || (flags & 2) || !(flags & 4) || (((flags >> 16) & 0xF) != 1)) {
            keepRef(entry);
            releaseRef(arg0->f40);
            arg0->f40 = entry;
            if (lbl_8023ADA8 == 0 || (((*(u32*)((char*)lbl_8023ADA8 + 0x24)) & 4) == 0))
                fn_800DE3D0();
            ((Vt48*)arg0->f40->vt)->slot48(arg0->f40, lbl_8023ADA8);
            fn_1_1F8C4C(arg0);
            if (lbl_8023ADA8 == 0 || (((*(u32*)((char*)lbl_8023ADA8 + 0x24)) & 4) == 0))
                fn_800DE3D0();
            ((Vt48*)arg0->f40->vt)->slot44(arg0->f40, lbl_8023ADA8);
        }
    }
}

extern "C" void fn_1_1F8B60(Self* arg0) {
    if (arg0->count30 != 0)
        fn_8005A814(arg0, arg0->arr34);
    if (arg0->f2C != 0)
        fn_8005A814(arg0, arg0->f50);
    for (s32 i = 0; i < arg0->f38->count8; i++) {
        Chunk* chunk = (Chunk*)arg0->f38->items10[i];
        keepRef((Rt*)chunk);
        fn_8005A814(arg0, chunk->arrC);
        chunk->arrC = 0;
        releaseRef((Rt*)chunk);
    }
    fn_80112FA0(arg0);
}

extern "C" s32 fn_1_1F8C4C(Self* arg0) {
    s32 flag = 0;
    Rt* sp10 = 0;
    Rt* sp8 = 0;
    List* list20 = arg0->f20;
    if (list20->count8 > 0) {
        flag = (flag | 1);
        flag = flag & ~7u;
        flag = flag | 4;
        flag = flag & ~0xF0000u;
        flag = flag | 0x10000u;
        Cache* cache = (Cache*)arg0->f40;
        ((Vt68*)cache->vt)->slotDC(cache, &flag, (s32)arg0->f2C * 6, 2, 0);
        Rt* first = (Rt*)list20->items10[0];
        keepRef(first);
        releaseRef(sp10);
        sp10 = first;
        keepRef(arg0->f40);
        releaseRef(((Cache*)first)->fC);
        ((Cache*)first)->fC = arg0->f40;
    } else {
        void* ctx = fn_8005A8B4(arg0);
        releaseRef(sp10);
        sp10 = (Rt*)fn_8009001C(ctx);
        void* ctx2 = fn_8005A8B4(arg0);
        releaseRef(arg0->f40);
        arg0->f40 = (Rt*)fn_800DE390(ctx2);
        flag = (flag | 1);
        flag = flag & ~7u;
        flag = flag | 4;
        flag = flag & ~0xF0000u;
        flag = flag | 0x10000u;
        Cache* cache = (Cache*)arg0->f40;
        ((Vt54*)cache->vt)->slot54(cache, &flag, (s32)arg0->f2C * 6, 2, 0);
        keepRef(arg0->f40);
        releaseRef(((Cache*)sp10)->fC);
        ((Cache*)sp10)->fC = arg0->f40;
        ((Vt68*)sp10->vt)->slot90(sp10, 3, 0, 0);
        fn_8005B9F8(list20, sp10);
    }
    Cache* cache = (Cache*)arg0->f40;
    f32 vec[3];
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 0.0f;
    s32 n = (s32)arg0->f2C * 6;
    for (s32 i = 0; i < n; i++) {
        ((Vt68*)cache->vt)->slot68(cache, i, vec);
        ((Vt68*)cache->vt)->slot98(cache, i, 0xFF00);
        ((Vt68*)cache->vt)->slotBC(cache, 0, i, vec);
    }
    arg0->f48 = 0;
    releaseRef(sp8);
    releaseRef(sp10);
    return 1;
}
