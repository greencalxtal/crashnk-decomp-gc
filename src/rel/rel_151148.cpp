// main_rel unit .text 0x151148-0x15127C
//
// Same object layouts as rel_150a6c.cpp (Ctx, Drv, State, Ent, Track): see that file.
#include "rel/twins.h"

struct Drv;

struct Ctx {
    void* owner;     // 0x00
    u8 p4[4];
    Drv* drv;        // 0x08
};

struct Track {       // object stored in Ent.obj
    void* owner;     // 0x00
    void* vt;        // 0x04
    u32 f8;          // 0x08
    u32 cap;         // 0x0C
    u32 cursor;      // 0x10
};

struct Ent {         // 0x10 bytes
    Track* obj;      // 0x00
    u8 f4;           // 0x04
    u8 p5[3];
    u32 cnt8;        // 0x08
    u8 fC;           // 0x0C
    u8 fD;           // 0x0D
    u8 pE[2];
};

struct Obj68 {
    u8 p0[0xC];
    u32 n;           // 0x0C
};

struct State {
    u32 f0;
    void** vt;       // 0x04
    u8 p08[0x14];
    void* obj1c;     // 0x1C
    u8 p20[0x14];
    u32 kind;        // 0x34
    u8 p38[0x18];
    Ent* ents;       // 0x50
    u32 cur;         // 0x54
    u32 c58;         // 0x58
    u32 c5c;         // 0x5C
    u32 c60;
    u32 c64;
    Obj68* o68;      // 0x68
};

struct Drv {
    u8 p0[8];
    State* st;       // 0x08
    u8 p0c[4];
    void* result;    // 0x10
};

extern "C" {
extern void* fn_1_151008(void* self, void* arg);
}

static void** vt4(void* o) { return *(void***)((u8*)o + 4); }
static u32 vfn30(void* o) { return ((u32 (*)(void*))vt4(o)[0x30 / 4])(o); }
static void vfn80(void* o, void* arg) { ((void (*)(void*, void*))vt4(o)[0x80 / 4])(o, arg); }

extern "C" u32 fn_1_151148(Ctx* a) {
    Drv* b = a->drv;
    State* c = b->st;
    c->c58 = 0;
    c->c5c = 0;
    c->c60 = 0;
    c->c64 = 0;
    c->cur = 0;
    Ent* ents = c->ents;
    u32 cnt = 0;
    u32 sum = 0;
    for (u32 i = 0; ents[i].obj != 0; i++) {
        vfn80(c, ents[i].obj);
        if (ents[i].f4 == 0) {
            cnt += 1;
            sum += vfn30(c);
        } else {
            u32 k = c->o68->n;
            cnt += k;
            sum += vfn30(c) * k;
        }
    }
    c->c58 = cnt;
    c->c5c = sum;
    Ent* e = &ents[c->cur];
    e->obj->cursor = 0;
    e->cnt8 = 0;
    e->fC = 0;
    e->fD = 0;
    vfn80(c, e->obj);
    b->result = fn_1_151008(a->owner, a->drv);
    return 1;
}
