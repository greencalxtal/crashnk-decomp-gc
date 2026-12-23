// main_rel unit .text 0x150A6C-0x151008
//
// Layouts read from the retail instructions (names are placeholders):
//   Ctx    a: a->owner (vptr object, allocator at vtable+0x1C), a->drv
//   Drv    b: b->st (State), b->result (the node the function leaves behind)
//   State  c: vptr at +4, kind (+0x34), ents (+0x50, 0x10-byte entries), cur (+0x54),
//             obj1c (+0x1C), counters c60/c64 (+0x60/+0x64), o68 (+0x68)
//   Node      owner(+0) vptr(+4) f8 fC; retail writes the vptr several times, only the last store is kept.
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
    u32 c58;
    u32 c5c;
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

struct Node {        // 0x10 bytes
    void* owner;     // 0x00
    void* vt;        // 0x04
    void* f8;        // 0x08
    void* fC;        // 0x0C
};

typedef void* (*AllocFn)(void* self, u32 size);

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1D374;
extern char lbl_1_data_1D460;
extern char lbl_1_data_1D4D4;
extern char lbl_1_data_1D3B0;
extern void* fn_1_151008(void* self, void* arg);
}

static void** vt4(void* o) { return *(void***)((u8*)o + 4); }
static u32 vfn30(void* o) { return ((u32 (*)(void*))vt4(o)[0x30 / 4])(o); }
static void vfn80(void* o, void* arg) { ((void (*)(void*, void*))vt4(o)[0x80 / 4])(o, arg); }
static u32 vfn88(void* o) { return ((u32 (*)(void*))vt4(o)[0x88 / 4])(o); }
static u32 vfn8c(void* o) { return ((u32 (*)(void*))vt4(o)[0x8C / 4])(o); }

// Allocates a node from the owner's allocator (vtable+0x1C), 0x10 bytes; NULL on failure.
// The vtable is stored in three steps as retail does; the last store is the one that stays.
static Node* new_node(void* owner, void* b, void* vt) {
    Node* n = (Node*)((AllocFn)(*(void***)owner)[0x1C / 4])(owner, 0x10);
    if (n != 0) {
        n->owner = owner;
        n->vt = &lbl_1_data_1C858;
        n->f8 = b;
        n->fC = (void*)1;
        n->vt = &lbl_1_data_1C844;
        n->vt = vt;
    }
    return n;
}

extern "C" u32 fn_1_150A6C(Ctx* a) {
    Drv* b = a->drv;
    State* c = b->st;
    Ent* e = &c->ents[c->cur];
    Node* node;
    if (c->kind == 0x12) {
        e->cnt8++;
        e->fC = 1;
        node = new_node(a->owner, b, &lbl_1_data_1D374);
    } else if (c->kind == 5) {
        if (e->f4 != 0) {
            c->c60++;
            u32 old = c->c64;
            c->c64 = old + vfn30(c);
        }
        node = new_node(a->owner, b, &lbl_1_data_1D374);
    } else {
        node = new_node(a->owner, b, &lbl_1_data_1D460);
    }
    b->result = node;
    return 1;
}

extern "C" u32 fn_1_150C68(Ctx* a) {
    Drv* b = a->drv;
    State* c = b->st;
    Ent* e = &c->ents[c->cur];
    e->cnt8++;
    b->result = new_node(a->owner, b, &lbl_1_data_1D374);
    return 1;
}

// Retail tail shared by the cursor paths: fn_1_151008 builds the chain, its result goes to b->result.
static u32 chain_result(Ctx* a, Drv* b) {
    b->result = fn_1_151008(a->owner, a->drv);
    return 4;
}

extern "C" u32 fn_1_150D24(Ctx* a) {
    Drv* b = a->drv;
    State* c = b->st;
    u32 cur = c->cur;
    Ent* ents = c->ents;
    Ent* e = &ents[cur];
    Track* x = e->obj;
    if (x->cursor < x->cap - 1) {
        x->cursor++;
        return chain_result(a, b);
    }
    u32 n = vfn8c(c->obj1c);
    if (n >= 1) {
        u32 total = vfn30(c);
        if (vfn88(c->obj1c) >= total) {
            e->fD = 1;
        }
    }
    c->cur = cur + 1;
    Ent* ne = &ents[cur + 1];
    if (ne->obj != 0) {
        ne->obj->cursor = 0;
        ne->cnt8 = 0;
        ne->fC = 0;
        ne->fD = 0;
        vfn80(c, ne->obj);
        return chain_result(a, b);
    }
    u32 found = 0;
    for (u32 i = 0; i < cur + 1; i++) {
        Ent* ei = &ents[i];
        vfn80(c, ei->obj);
        if (ei->cnt8 != ei->obj->cap) {
            if (ei->f4 == 0) {
                c->c60++;
                u32 old = c->c64;
                c->c64 = old + vfn30(c);
            }
            found = 1;
        }
    }
    void* vt = &lbl_1_data_1D3B0;
    if (found) {
        u32 c60 = c->c60;
        u32 m = vfn8c(c->obj1c);
        if (c60 > m || c->c64 > vfn88(c->obj1c)) {
            vt = &lbl_1_data_1D4D4;
        }
    }
    b->result = new_node(a->owner, b, vt);
    return 4;
}
