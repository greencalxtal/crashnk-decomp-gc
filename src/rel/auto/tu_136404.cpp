// REL unit .text 0x136404..0x136548: a 16-slot table of timer nodes with a
// sink object (+0x44), its init, and the per-slot tick and release.
#include "rel/block_heap.h"

extern "C" {
void fn_80006E00(void* p);

// Table layout shared with auto/tu_136568.cpp and auto/tu_136c2c.cpp.
struct SlotTable {
    void* slot[16];  // 0x00: node pointers
    u32 f40;         // 0x40
    void* sink;      // 0x44: object whose vf2C is called per slot
    u32 chan;        // 0x48
    u8 f4C;          // 0x4C
    u8 pad4D[3];
    u32 f50;         // 0x50
    u32 f54;         // 0x54
};

// Node in a slot: obj->vf2C(arg) fires when the counter c reaches limit.
struct SlotNode {
    void* obj;    // 0x00
    void* arg;    // 0x04
    u32 period;   // 0x08
    u32 c;        // 0x0C
    u32 limit;    // 0x10
};

void fn_1_136404(void* self, void* obj) {
    SlotTable* t = (SlotTable*)self;
    for (s32 i = 0; i < 16; i++) t->slot[i] = 0;
    t->f40 = 0;
    t->sink = obj;
}

void* fn_1_13642C(void* self, s32 flag) {
    SlotTable* t = (SlotTable*)self;
    if (t == 0) return self;
    for (s32 i = 0; i < 16; i++) {
        SlotNode* n = (SlotNode*)t->slot[i];
        if (n != 0) {
            while (n->c != n->limit) n->c = (n->c + 1) % n->period;
            HEAP_VCALL(void (*)(void*, void*), n->obj, 0x2C)(n->obj, n->arg);
        }
        HEAP_VCALL(void (*)(void*, void*), t->sink, 0x2C)(t->sink, t->slot[i]);
    }
    if ((short)flag > 0) fn_80006E00(self);
    return self;
}

void* fn_1_1364FC(void* self, void* obj, u32 arg) {
    SlotTable* t = (SlotTable*)self;
    fn_1_136404(self, obj);
    t->chan = arg;
    t->f4C = 0;
    t->f54 = 0;
    return self;
}
}
