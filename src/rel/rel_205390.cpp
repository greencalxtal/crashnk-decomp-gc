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

extern "C" int fn_1_204EF8(SmokeObj* self, SmokeDesc* desc);

extern "C" void fn_1_205334(SmokeObj* self);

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
