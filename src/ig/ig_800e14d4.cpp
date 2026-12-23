// main unit .text 0x800E14D4-0x800E1F24
#include "ig/ig_types.h"

struct Vec4f {
    igF32 x, y, z, w;
    void set(igF32 ax, igF32 ay, igF32 az, igF32 aw) {
        x = ax;
        y = ay;
        z = az;
        w = aw;
    }
};

struct Vec3f {
    igF32 x, y, z;
};

struct Sprite {
    Vec4f v00;
    Vec4f v10;
    Vec4f v20;
    Vec3f v30;
    Vec3f v3C;
    igF32 f48;
    igF32 f4C;
    igF32 f50;
    Vec3f v54;
    igS32 type;
    igF32 matrix[16];
    igU8 active;
    igU8 _A5;
    igU8 _A6;
};

struct SpriteState {
    igU16 count;
    igU16 capacity; /* of freeList */
    igU16 freeCount;
    igU16 _06;
    igU16* freeList;
    Sprite* sprites;
};

struct LightState;

struct SpriteManager;
struct SpriteManagerVtbl {
    igU8 _000[0x128];
    void (*remove)(SpriteManager* self, igS32 id);
    void (*setActive)(SpriteManager* self, igS32 id, igU8 active);
    igU8 _130[0x330 - 0x130];
    void (*setMatrix)(SpriteManager* self, igS32 a, igF32* matrix);
};

struct SpriteManager {
    SpriteManagerVtbl* vtbl;
    igU8 _004[0x4E8 - 4];
    SpriteState* state;
    igU8 _4EC;
    igU8 _4ED;
    LightState* light;
    igU8 _4F4[0x518 - 0x4F4];
    igU32 dirty;
};

struct Pool;
struct PoolVtbl {
    igU8 _00[0xBC];
    void* (*allocAligned)(Pool* self, igU32 a, igU32 b);
    igU32 _C0;
    void* (*realloc)(Pool* self, void* ptr, igU32 size);
};
struct Pool {
    PoolVtbl* vtbl;
};

struct List {
    void* vtbl;
    igU32 refCount;
    igS32 count;
    igS32 capacity;
    Sprite** data;
};

extern "C" {
extern const igF32 lbl_801E74A0[]; /* 180.0f */
extern const igF32 lbl_801E74A4[]; /* 1.0f */
extern const igF32 lbl_801E74A8[]; /* 0.0f */
extern const igF32 lbl_801E74AC[]; /* 128.0f */
extern igU8 lbl_8023B275[];
extern igF32 lbl_8023B278[];
extern List* lbl_8023B2B8[];

void* memset(void* dst, int value, unsigned long size);
void fn_800282F4(List* self, igS32 need, igS32 elemSize);
void fn_800288A4(List* self, igS32 idx);
List* fn_80028AD4(void* pool);
void* fn_8004B0E8(igU32 size);
void* fn_8004B124(igU32 size, void* pool);
void* fn_8004B2C0(void* block, igU32 size);
void fn_8004B2E0(void* block);
void fn_8004B32C(void* block);
Pool* fn_8004B38C(void* block);
void fn_800590E4(void* object);
void* fn_8005A8B4(void* self);
void fn_800A66FC(igF32* matrix);
void fn_800E2E8C(LightState* light);
}

static inline Sprite* getSprite(SpriteManager* self, igS32 id) {
    return &self->state->sprites[id];
}

static inline bool isUsed(SpriteState* state, igS32 id) {
    if (id < state->count && id >= 0) {
        for (igS32 i = 0; i < state->freeCount; i++) {
            if (id == state->freeList[i]) {
                return false;
            }
        }
        return true;
    }
    return false;
}

extern "C" {

#ifndef PORT
#pragma dont_inline on /* retail calls it from fn_800E1800 */
#endif
void fn_800E14D4(Sprite* sprite) {
    sprite->_A5 = 0xFF;
    sprite->_A6 = 0xFF;
    sprite->f4C = lbl_801E74A0[0];
    sprite->v54.x = lbl_801E74A4[0];
    sprite->v54.y = lbl_801E74A8[0];
    sprite->v54.z = lbl_801E74A8[0];
    sprite->f50 = lbl_801E74A8[0];
    sprite->active = 0;
    sprite->type = 0;
    fn_800A66FC(sprite->matrix);
}
#ifndef PORT
#pragma dont_inline reset
#endif

void fn_800E1548(SpriteManager* self, igU8 value) {
    if (value != self->_4ED) {
        self->_4ED = value;
        self->dirty |= 0x100;
        self->dirty |= 0x40;
    }
}

igU8 fn_800E1578(SpriteManager* self) {
    return self->_4ED;
}

void fn_800E1580(SpriteManager* self) {
    SpriteState* state = (SpriteState*)fn_8004B0E8(sizeof(SpriteState));
    if (state != 0) {
        Pool* pool = fn_8004B38C(state);
        state->sprites = (Sprite*)pool->vtbl->allocAligned(pool, 32, sizeof(Sprite));
        state->freeList = (igU16*)pool->vtbl->allocAligned(pool, 32, sizeof(igU16));
        state->capacity = 32;
        state->count = 32;
        state->freeCount = 32;
        for (igS32 i = 0; i < 32; i++) {
            state->freeList[i] = i;
        }
    }
    self->state = state;
    LightState* light = (LightState*)fn_8004B124(0x58, fn_8005A8B4(self));
    if (light != 0) {
        fn_800E2E8C(light);
    }
    self->light = light;
    fn_800E2E8C(self->light);
    fn_800A66FC(lbl_8023B278);
    self->_4ED = 1;
    lbl_8023B2B8[0] = fn_80028AD4(0);
}

void fn_800E168C(SpriteManager* self) {
    for (igS32 id = self->state->count - 1; id > -1; id--) {
        if (isUsed(self->state, id)) {
            self->vtbl->remove(self, id);
        }
    }
    SpriteState* state = self->state;
    if (state != 0) {
        fn_8004B2E0(state->sprites);
        fn_8004B2E0(state->freeList);
        fn_8004B32C(state);
    }
    self->state = 0;
    if (self->light != 0) {
        fn_8004B32C(self->light);
    }
    lbl_8023B2B8[0]->refCount--;
    if ((lbl_8023B2B8[0]->refCount & 0x7FFFFF) == 0) {
        fn_800590E4(lbl_8023B2B8[0]);
    }
    lbl_8023B2B8[0] = 0;
}

void fn_800E17C0(SpriteManager* self, igU8 value) {
    if (lbl_8023B275[0] != 0) {
        value = 0;
    }
    if (self->_4EC != value) {
        self->_4EC = value;
        self->dirty |= 0x100;
    }
}

igU8 fn_800E17F8(SpriteManager* self) {
    return self->_4EC;
}

igS32 fn_800E1800(SpriteManager* self, igS32 type) {
    SpriteState* state = self->state;
    if (state->freeCount == 0) {
        state->sprites = (Sprite*)fn_8004B2C0(state->sprites, (state->count + 4) * sizeof(Sprite));
        memset(&state->sprites[state->count], 0, 4 * sizeof(Sprite));
        if ((igS32)state->capacity < 4) {
            Pool* pool = fn_8004B38C(state);
            state->freeList = (igU16*)pool->vtbl->realloc(pool, state->freeList, 4 * sizeof(igU16));
            state->capacity = 4;
        }
        for (igS32 i = 0; i < 4; i++) {
            state->freeList[i] = state->count + i;
        }
        state->freeCount = 4;
        state->count += 4;
    }
    igU16 id = state->freeList[state->freeCount - 1];
    state->freeCount--;
    Sprite* sprite = getSprite(self, id);
    fn_800E14D4(sprite);
    sprite->type = type;
    return id;
}

void fn_800E192C(SpriteManager* self, igS32 id) {
    Sprite* sprite = getSprite(self, id);
    if (sprite == 0) {
        return;
    }
    if (sprite->active != 0) {
        self->vtbl->setActive(self, id, 0);
    }
    SpriteState* state = self->state;
    if (id < state->count && id >= 0) {
        if (state->freeCount >= state->capacity) {
            Pool* pool = fn_8004B38C(state);
            state->capacity += 8;
            state->freeList = (igU16*)pool->vtbl->realloc(pool, state->freeList,
                                                          state->capacity * sizeof(igU16));
        }
        state->freeList[state->freeCount] = id;
        state->freeCount++;
    }
}

igS32 fn_800E1A14(SpriteManager* self, igS32 id, igU8 active) {
    Sprite* sprite = getSprite(self, id);
    if (sprite == 0) {
        return 0;
    }
    if (sprite->active == active) {
        return 1;
    }
    if (active != 0) {
        sprite->active = 1;
        switch (sprite->type) {
        case 0:
            sprite->f48 = lbl_801E74A8[0];
            sprite->f4C = lbl_801E74A0[0];
            break;
        case 1:
            sprite->f48 = lbl_801E74A4[0];
            sprite->f4C = lbl_801E74A0[0];
            break;
        case 2:
            sprite->f48 = lbl_801E74A4[0];
            break;
        }
        List* list = lbl_8023B2B8[0];
        igS32 n = list->count;
        if (n < list->capacity) {
            list->count = n + 1;
        } else {
            fn_800282F4(list, n + 1, 4);
        }
        list->data[n] = sprite;
        self->dirty |= 0x100;
    } else {
        sprite->active = 0;
        List* list = lbl_8023B2B8[0];
        igS32 found = -1;
        for (igS32 i = 0; i < list->count; i++) {
            if (sprite == list->data[i]) {
                found = i;
                break;
            }
        }
        fn_800288A4(list, found);
        self->dirty |= 0x100;
    }
    return 1;
}

igU8 fn_800E1BA4(SpriteManager* self, igS32 id) {
    return self->state->sprites[id].active;
}

igS32 fn_800E1BBC(SpriteManager* self, igS32 id) {
    return self->state->sprites[id].type;
}

void fn_800E1BD4(SpriteManager* self, igS32 id, const Vec4f* v) {
    Sprite* sprite = getSprite(self, id);
    if (sprite != 0) {
        sprite->v10.x = v->x;
        sprite->v10.y = v->y;
        sprite->v10.z = v->z;
        sprite->v10.w = v->w;
        self->dirty |= 0x100;
    }
}

void fn_800E1C18(SpriteManager* self, igS32 id, const Vec4f* v) {
    Sprite* sprite = getSprite(self, id);
    if (sprite != 0) {
        sprite->v20.x = v->x;
        sprite->v20.y = v->y;
        sprite->v20.z = v->z;
        sprite->v20.w = v->w;
        self->dirty |= 0x100;
    }
}

void fn_800E1C5C(SpriteManager* self, igS32 id, const Vec4f* v) {
    Sprite* sprite = getSprite(self, id);
    if (sprite != 0) {
        sprite->v00.x = v->x;
        sprite->v00.y = v->y;
        sprite->v00.z = v->z;
        sprite->v00.w = v->w;
        self->dirty |= 0x100;
    }
}

void fn_800E1CA0(SpriteManager* self, igS32 id, const Vec3f* v) {
    Sprite* sprite = getSprite(self, id);
    if (sprite != 0) {
        if (sprite->type == 0) {
            sprite->v30.x = -v->x;
            sprite->v30.y = -v->y;
            sprite->v30.z = -v->z;
            self->vtbl->setMatrix(self, 1, sprite->matrix);
        } else if (sprite->type == 2) {
            sprite->v30.x = v->x;
            sprite->v30.y = v->y;
            sprite->v30.z = v->z;
            self->vtbl->setMatrix(self, 1, sprite->matrix);
        }
        self->dirty |= 0x100;
    }
}

void fn_800E1D6C(SpriteManager* self, igS32 id, const Vec3f* v) {
    Sprite* sprite = getSprite(self, id);
    if (sprite != 0) {
        sprite->v3C.x = v->x;
        sprite->v3C.y = v->y;
        sprite->v3C.z = v->z;
        if (sprite->type != 0) {
            self->vtbl->setMatrix(self, 1, sprite->matrix);
        }
        self->dirty |= 0x100;
    }
}

void fn_800E1DF0(SpriteManager* self, igS32 id, igF32 value) {
    Sprite* sprite = getSprite(self, id);
    if (sprite != 0) {
        sprite->f4C = value;
        self->dirty |= 0x100;
    }
}

void fn_800E1E18(SpriteManager* self, igS32 id, igF32 value) {
    Sprite* sprite = getSprite(self, id);
    if (sprite != 0) {
        sprite->f50 = lbl_801E74AC[0] * value;
        self->dirty |= 0x100;
    }
}

void fn_800E1E4C(SpriteManager* self, igS32 id, const Vec3f* v) {
    Sprite* sprite = getSprite(self, id);
    if (sprite != 0) {
        sprite->v54.x = v->x;
        sprite->v54.y = v->y;
        sprite->v54.z = v->z;
        self->dirty |= 0x100;
    }
}

void fn_800E1E88(SpriteManager* self, igS32 id, Vec4f* out) {
    Sprite* sprite = getSprite(self, id);
    out->set(sprite->v10.x, sprite->v10.y, sprite->v10.z, sprite->v10.w);
}

void fn_800E1EBC(SpriteManager* self, igS32 id, Vec4f* out) {
    Sprite* sprite = getSprite(self, id);
    out->set(sprite->v00.x, sprite->v00.y, sprite->v00.z, sprite->v00.w);
}

void fn_800E1EF0(SpriteManager* self, igS32 id, Vec4f* out) {
    Sprite* sprite = getSprite(self, id);
    out->set(sprite->v20.x, sprite->v20.y, sprite->v20.z, sprite->v20.w);
}
}
