// main_rel unit .text 0x204EF8-0x205430
#include "rel/vv_smoke_gen.h"

// Creation parameters (built by fn_1_1DBA08 and its twins).
struct SmokeDesc {
    u32 count;        // 0x00
    float x4;
    u8 x8;
    u8 pad9[3];
    u8 xC[0x2C - 0xC];
    float x2C[10];      // 0x2C..0x50
    float x54[3];
    SmokeArgs args;   // 0x60
    u32 x70;
    u8 x74;
    u8 pad75[3];
    float x78[4];
    float x88[3];
    float x94[3];
    float xA0[3];
    float xAC[3];
    float xB8[3];
    Node* bounds;     // 0xC4
    u8 xC8;
};

extern "C" {
u8 fn_1_2038BC(SmokeObj* self, SmokeArgs* args);
void* fn_8005A648(void* self, u32 size);
u8* fn_1_1F9FBC(Node* owner, u32 count);
u32 fn_1_1F9964(Node* owner, void* desc);
void* fn_8005A8B4(void* self);
Node* fn_800ACECC(void* pool);
void fn_1_205334(SmokeObj* self);
extern float lbl_1_rodata_17618;   // 0.0f
extern float lbl_1_rodata_1761C;   // 5.0f
extern float lbl_1_rodata_17620;   // 1.0f
}

#define AT(type, off) (*(type*)((u8*)self + (off)))
#define F(off) AT(float, off)

struct Link {
    Link* next;
    Link* prev;
};

// Empties the list at +0x38 and pushes every particle onto the one at +0x40.
static inline void resetLists(SmokeObj* self) {
    Link* used = &AT(Link, 0x38);
    Link* live = &AT(Link, 0x40);
    AT(Link*, 0x38) = used;
    AT(Link*, 0x3C) = used;
    AT(Link*, 0x40) = live;
    AT(Link*, 0x44) = live;
    for (u32 i = 0; i < self->count; i++) {
        Link* n = (Link*)(self->particles + i * 0x4C);
        n->next = AT(Link*, 0x40);
        n->prev = live;
        AT(Link*, 0x40)->prev = n;
        AT(Link*, 0x40) = n;
    }
}

extern "C" int fn_1_204EF8(SmokeObj* self, SmokeDesc* desc) {
    if (desc->count == 0 || self->swapData) return 0;
    if (!fn_1_2038BC(self, &desc->args)) return 0;
    self->count = desc->count;
    self->particles = (u8*)fn_8005A648(self, self->count * 0x4C);
    self->records = fn_1_1F9FBC(self->owner, self->count);
    self->recordCount = self->owner->sizeA4(self->records);
    AT(u32, 0x68) = fn_1_1F9964(self->owner, desc->xC);
    F(0x5C) = desc->x2C[0];
    F(0x60) = desc->x2C[1];
    F(0x64) = desc->x2C[2];
    F(0x6C) = desc->x2C[6];
    F(0x70) = desc->x2C[7];
    F(0x74) = desc->x2C[8];
    F(0x78) = desc->x2C[9];
    AT(u32, 0x7C) = desc->x70;
    AT(u8, 0x8C) = desc->x74;
    F(0x80) = desc->xAC[0];
    F(0x84) = desc->xAC[1];
    F(0x88) = desc->xAC[2];
    F(0xC4) = desc->x94[0];
    F(0xC8) = desc->x94[1];
    F(0xCC) = desc->x94[2];
    F(0xD4) = desc->xA0[0];
    F(0xD8) = desc->xA0[1];
    F(0xDC) = desc->xA0[2];
    for (short i = 0; i <= 2; i++) {
        if (lbl_1_rodata_17618 != desc->xA0[i])
            F(0xE0 + i * 4) = lbl_1_rodata_17618;
        else
            F(0xE0 + i * 4) = lbl_1_rodata_17620;
    }
    F(0x94) = desc->x2C[3];
    F(0x98) = desc->x2C[4];
    F(0x9C) = desc->x2C[5];
    F(0xA0) = desc->x54[0];
    F(0xA4) = desc->x54[1];
    F(0xA8) = desc->x54[2];
    F(0xB8) = desc->x88[0];
    F(0xBC) = desc->x88[1];
    F(0xC0) = desc->x88[2];
    F(0xAC) = desc->xB8[0];
    F(0xB0) = desc->xB8[1];
    F(0xB4) = desc->xB8[2];
    F(0xEC) = desc->x78[0];
    F(0xF0) = desc->x78[1];
    F(0xF4) = desc->x78[2];
    F(0xF8) = desc->x78[3];
    if (AT(u8, 0x8C))
        *(u32*)((u8*)self->owner + 0x3C) = 1;
    else
        *(u32*)((u8*)self->owner + 0x3C) = 0;
    ((Node*)self)->update80();
    fn_1_205334(self);
    AT(u8, 0x4D) = 0;
    F(0x48) = desc->x4;
    F(0x50) = F(0x48);
    AT(u8, 0x4C) = desc->x8;
    AT(u32, 0x100) = 1;
    if (desc->xC8)
        AT(u32, 0x100) &= ~2;
    else
        AT(u32, 0x100) |= 2;
    // NodeRef assignment takes the reference itself; a temporary NodeRef would
    // drop one on destruction.
    if (desc->bounds) self->bounds = *(NodeRef*)&desc->bounds;
    if (AT(u8, 0x8C) && self->bounds.p == 0) {
        NodeRef sphere(fn_800ACECC(fn_8005A8B4(self)));
        float life = F(0xF4) / F(0xF8) + (F(0xF4) - F(0xEC)) / F(0xF0);
        float size = F(0x6C) > F(0x70) ? F(0x6C) : F(0x70);
        float speed = F(0xA4) > F(0xA8) ? F(0xA4) : F(0xA8);
        float radius = life * speed + size;
        sphere.p->x8 = F(0x5C);
        sphere.p->xC = F(0x60);
        sphere.p->x10 = F(0x64);
        sphere.p->x14 = radius > lbl_1_rodata_1761C ? radius : lbl_1_rodata_1761C;
        self->bounds = sphere;
    }
    AT(int, 0x10C) = -1;
    AT(int, 0x110) = -1;
    self->swapData = 1;
    return 1;
}

extern "C" void fn_1_205334(SmokeObj* self) {
    resetLists(self);
}

extern "C" int fn_1_205390(SmokeObj* self) {
    AT(u8, 0x4D) = 0;
    resetLists(self);
    F(0x50) = F(0x48);
    AT(int, 0x10C) = -1;
    AT(int, 0x110) = -1;
    return 1;
}

extern "C" int fn_1_205408(SmokeObj* self) {
    AT(u8, 0x4D) = 1;
    F(0x50) = F(0x48);
    return 1;
}

extern "C" int fn_1_205420(SmokeObj* self) {
    AT(u8, 0x4D) = 0;
    return 1;
}
