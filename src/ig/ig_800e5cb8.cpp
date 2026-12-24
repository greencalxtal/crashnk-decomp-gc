// ig unit .text 0x800E5CB8-0x800E619C
// Texture object reset/release and material texture-pool setup/teardown.

#include "ig/ig_types.h"

typedef igU8 u8;
typedef igU16 u16;
typedef igU32 u32;
typedef igS32 s32;

struct RefObj {
    u8 _00[4];
    u32 refCount;  // +0x04, low 23 bits
    u8 _08[0x2C];
    void* data;    // +0x34
};

struct Tex {
    s32 f00;            // +0x00
    u8 _04[4];
    s32 f08, f0C, f10, f14;
    s32 state;          // +0x18
    u8 _1C[4];
    s32 f20, f24, f28;
    u8 _2C[4];
    RefObj* image;      // +0x30
    void* data;         // +0x34
    RefObj** levels;    // +0x38
    s32 f3C;            // +0x3C
    u8 _40[8];
    s32 mapId;          // +0x48
    u8 _4C[0x2C];
    s32 f78, f7C, f80, f84;
    s32 f88;            // +0x88
    u8 _8C[4];
    s32 f90;            // +0x90
    u8 _94[4];
    u32 stamp;          // +0x98
    u8 _9C[5];
    u8 active;          // +0xA1
};

struct TexPool {
    u16 capacity;   // +0x00
    u16 size;       // +0x02
    u16 freeCount;  // +0x04
    u16 _06;
    u16* freeList;  // +0x08
    void* data;     // +0x0C
};

struct Material {
    u8 _000[0x13C];
    TexPool* texPool;    // +0x13C
    s32 texIdx[16];      // +0x140
    u8 _180[4];
    s32 f184;            // +0x184
    u8 _188[4];
    u32 stamp;           // +0x18C
    u32 usedMask;        // +0x190
    u8 _194[9];
    u8 enable[16];       // +0x19D
    u8 _1AD[0x2B4 - 0x1AD];
    s32 count;           // +0x2B4
    u8 _2B8[0x348 - 0x2B8];
    u8 indChan[16];      // +0x348
    u8 _358[0x518 - 0x358];
    u32 flags;           // +0x518
    u8 _51C[0x698 - 0x51C];
    u8 f698[16];         // +0x698
};

struct SharedBuf {
    void* data;   // +0x00
    s32 a;        // +0x04
    s32 b;        // +0x08
};

struct FormatEntry {
    s32 format;
    u8 _04[0x10];
};

struct MetaOwner {
    u8 _00[0x38];
    void* meta;
};

typedef void* (*AllocFn)(void* self, int align, int bytes);

extern "C" {
void fn_800590E4(void* p);
void fn_8004B2E0(void* p);
void fn_8004B32C(void* block);
void* fn_8004B0E8(igU32 size);
void* fn_8004B38C(void* p);
void fn_8013FF58(void* meta, igS32 idx, char* name, void* addr, igU8 value, igS32 flag);
void* fn_800E7E30(s32 i, s32* a, s32* b);
void fn_800E61A4(Material* self);
void fn_800E5CB8();
extern u8 lbl_8023BF4C[];
extern u8* lbl_8023DF4C;
extern FormatEntry lbl_80212A58[];
extern MetaOwner* lbl_802329D0;
extern u8 lbl_8023E161;
extern char lbl_80212D48[];
extern SharedBuf lbl_8023E174[3];
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_800E5CB8;
#pragma force_active off

static inline void release(RefObj* o) {
    if (o != 0) {
        o->refCount--;
        if ((o->refCount & 0x7FFFFF) == 0) {
            fn_800590E4(o);
        }
    }
}

extern "C" void fn_800E5CB8() {
    lbl_8023DF4C = lbl_8023BF4C + 0x2000;
}

extern "C" s32 fn_800E5CD0(s32 format) {
    for (s32 i = 0; i < 31; i++) {
        if (format == lbl_80212A58[i].format) {
            return i;
        }
    }
    return 0;
}

extern "C" void fn_800E5D10(Tex* self) {
    self->f00 = 7;
    self->f08 = 1;
    self->f0C = 1;
    self->f10 = 1;
    self->f14 = 1;
    self->f78 = 0;
    self->f7C = 0x20;
    self->f80 = 0;
    self->f84 = 0x20;
    self->state = 0;
    self->f20 = -1;
    self->f24 = -1;
    self->f28 = -1;
    release(self->image);
    self->image = 0;
    self->data = 0;
    self->levels = 0;
    self->f3C = 0;
    self->mapId = -1;
    self->f88 = 0x1C00;
    self->active = 0;
    self->f90 = 0;
    self->stamp = 0;
}

extern "C" void fn_800E5DD8(Tex* self) {
    if (self->state != 2) {
        void* data = self->data;
        if (data != 0 && (self->image == 0 || data != self->image->data)) {
            fn_8004B2E0(data);
        }
    }
    self->data = 0;
    release(self->image);
    self->image = 0;
    if (self->levels != 0) {
        for (u32 i = 0; i < 8; i++) {
            release(self->levels[i]);
            self->levels[i] = 0;
        }
        fn_8004B2E0(self->levels);
        self->levels = 0;
    }
    self->f3C = 0;
}

extern "C" void fn_800E5EE0(Material* self) {
    fn_8013FF58(lbl_802329D0->meta, 4, lbl_80212D48, &lbl_8023E161, lbl_8023E161, 1);

    TexPool* pool = (TexPool*)fn_8004B0E8(sizeof(TexPool));
    if (pool != 0) {
        void* mem = fn_8004B38C(pool);
        pool->data = (*(AllocFn*)(*(u8**)mem + 0xBC))(mem, 0x40, 0xA4);
        pool->freeList = (u16*)(*(AllocFn*)(*(u8**)mem + 0xBC))(mem, 0x40, 2);
        pool->size = 0x40;
        pool->capacity = 0x40;
        pool->freeCount = 0x40;
        for (s32 i = 0; i < 0x40; i++) {
            pool->freeList[i] = i;
        }
    }
    self->texPool = pool;

    for (s32 i = 0; i < 16; i++) {
        self->texIdx[i] = -1;
        self->enable[i] = 0;
        self->indChan[i] = 1;
        self->f698[i] = 0;
    }
    self->count = 0;
    self->f184 = 1;
    self->flags |= 0x40;

    for (s32 j = 0; j < 3; j++) {
        SharedBuf* e = &lbl_8023E174[j];
        e->data = fn_800E7E30(j, &e->a, &e->b);
    }
    self->stamp = 1;
    self->usedMask = 0;
    fn_800E61A4(self);
}

static inline bool isLive(TexPool* pool, s32 idx) {
    if (idx < pool->capacity && idx >= 0) {
        for (s32 j = 0; j < pool->freeCount; j++) {
            if (idx == pool->freeList[j]) {
                return false;
            }
        }
        return true;
    }
    return false;
}

extern "C" void fn_800E6078(Material* self) {
    for (s32 i = self->texPool->capacity - 1; i > -1; i--) {
        if (isLive(self->texPool, i)) {
            (*(void (**)(Material*, s32))(*(u8**)self + 0x1FC))(self, i);
        }
    }
    TexPool* pool = self->texPool;
    if (pool != 0) {
        fn_8004B2E0(pool->data);
        fn_8004B2E0(pool->freeList);
        fn_8004B32C(pool);
    }
    self->texPool = 0;
    for (s32 j = 0; j < 3; j++) {
        if (lbl_8023E174[j].data != 0) {
            fn_8004B2E0(lbl_8023E174[j].data);
            lbl_8023E174[j].data = 0;
        }
    }
}
