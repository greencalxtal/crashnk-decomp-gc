// REL unit .text 0x169D44..0x16A190: replication priority of an entity and
// its serialisation through a per-frame cache stream.

#include "rel/vv_inlines.h"

struct Entity {
    void* f00;
    void** vtable;     // 0x04
    char pad08[4];
    u8 hidden;         // 0x0C
    float pos[3];      // 0x10
    float range;       // 0x1C
    float falloff;     // 0x20
    u8 pad24[4];
    BitStream* cache;  // 0x28
    u32 cacheFrame;    // 0x2C
};

struct Replica {
    char pad00[0x0C];
    float pos[3];  // 0x0C
    u32 lastSent;  // 0x18
};

extern "C" {
extern const float lbl_1_rodata_169D0;
extern const float lbl_1_rodata_169D4;
extern const float lbl_1_rodata_169D8;

float fn_1_169D44(Entity* e, Replica* r, u32 now, float dist) {
    if (e->hidden != 0)
        return lbl_1_rodata_169D0;
    if (r == 0) {
        if (dist < e->range * e->range)
            return lbl_1_rodata_169D0;
        return lbl_1_rodata_169D4;
    }
    if (dist < lbl_1_rodata_169D8)
        return lbl_1_rodata_169D0;
    if (now - r->lastSent >= 2000)
        return lbl_1_rodata_169D0;

    float range2 = e->range * e->range;
    float falloff2 = e->falloff * e->falloff;
    float near = dist / range2;
    float dx = e->pos[0] - r->pos[0];
    float dz = e->pos[2] - r->pos[2];
    float dy = e->pos[1] - r->pos[1];
    float moved = dx * dx + dy * dy + dz * dz;
    if (near >= lbl_1_rodata_169D0)
        near = lbl_1_rodata_169D0;
    moved /= falloff2;
    float scale = lbl_1_rodata_169D0 - near;
    if (moved >= lbl_1_rodata_169D0)
        moved = lbl_1_rodata_169D0;
    return scale * moved;
}

static inline void serialize(Entity* e, BitStream* s) {
    ((void (*)(Entity*, BitStream*))e->vtable[3])(e, s);
}

void fn_1_169E50(Entity* e, BitStream* s, u32 now) {
    if (e->cache != 0) {
        if (now == e->cacheFrame) {
            s->append(e->cache);
        } else {
            e->cache->end = 0;
            e->cache->pos = 0;
            serialize(e, e->cache);
            e->cacheFrame = now;
            s->append(e->cache);
        }
    } else {
        serialize(e, s);
    }
}
}
