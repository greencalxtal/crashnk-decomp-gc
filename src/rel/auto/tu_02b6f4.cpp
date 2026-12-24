// main_rel unit .text 0x2B6F4-0x2B924
// Calls a virtual on every kind-0x10 object within a squared-root distance of a
// point.

#include "fake_tgmath.h"
#include "rel/slot_mgr.h"

extern "C" const float lbl_1_rodata_14140;

struct Hit {
    u32 unk0;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void hit();   // +0x28
};

extern "C" void fn_1_2B6F4(SlotMgr* self, const float* pos, float radius) {
    Iterator it = fn_1_2D79C(self, 0x10, 0xff);
    float x = pos[0];
    float y = pos[1];
    float z = pos[2];
    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
        Object* object = it.cur.node->object;
        float dx = x - object->pos[0];
        float dy = y - object->pos[1];
        float dz = z - object->pos[2];
        if (sqrtf(dx * dx + dy * dy + dz * dz) < radius) {
            ((Hit*)it.cur.node->object)->hit();
        }
        it.next();
    }
}
