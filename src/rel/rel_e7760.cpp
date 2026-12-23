// REL unit .text 0xE7760..0xE77C8 (HUD: forwards a call to every child entry).
//
// The Hud keeps a child list at 0x14 (200 pointers) and its count at 0x334.
// Each child's vtable slot 0x14 is called with the child as the only argument.

typedef unsigned char u8;
typedef signed int s32;

struct Child;

struct ChildVT {
    u8 pad00[0x14];
    void (*slot14)(Child* self);                   // 0x14
};

struct Child {
    u8 pad00[4];
    const ChildVT* vt;                             // 0x04
};

struct HudChildren {
    u8 pad00[0x14];
    Child* child[200];                             // 0x014
    s32 childCount;                                // 0x334
};

extern "C" void fn_1_E7760(HudChildren* h) {
    for (s32 i = 0; i < h->childCount; i++) {
        Child* c = h->child[i];
        c->vt->slot14(c);
    }
}
