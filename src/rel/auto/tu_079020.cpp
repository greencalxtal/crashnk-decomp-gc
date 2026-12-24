// main_rel unit .text 0x79020-0x790FC
// Weighted mean of the three difficulty factors for the best-placed car.
#include "dolphin/types.h"

extern "C" void* fn_1_79430(void* self);
extern "C" f32 fn_1_79104(char* self, void* ent);
extern "C" f32 fn_1_79234(char* self, void* ent);
extern "C" f32 fn_1_792CC(char* self, void* ent);

struct Difficulty {
    u8 pad0[0x14];
    u32 time;          // 0x14
    u32 unk18;
    u32 step;          // 0x1C
    f32 value;         // 0x20
    u8 pad24[4];
    f32 rank;          // 0x28
    u8 pad2C[0x104];
    f32 hits;          // 0x130
    u8 pad134[0x104];
    f32 recent;        // 0x238
    f32 rankWeight;    // 0x23C
    f32 hitsWeight;    // 0x240
    f32 recentWeight;  // 0x244
    f32 totalWeight;   // 0x248
};

extern "C" void fn_1_79020(Difficulty* self) {
    self->time += self->step;
    void* ent = fn_1_79430(self);
    self->rank = fn_1_79104((char*)self, ent);
    self->hits = fn_1_79234((char*)self, ent);
    self->recent = fn_1_792CC((char*)self, ent);
    self->value = self->rank * self->rankWeight;
    self->value += self->hits * self->hitsWeight;
    self->value += self->recent * self->recentWeight;
    self->totalWeight = self->rankWeight + self->hitsWeight + self->recentWeight;
    self->value /= self->totalWeight;
}
