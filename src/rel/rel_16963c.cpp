// REL unit .text 0x16963C..0x1697EC: flag setter of the manager at self+0x0C
// and the copy of a received bit stream into its stream (manager+0x0C).

#include "rel/vv_inlines.h"

struct Manager {
    char pad00[0x0C];
    BitStream* stream;  // 0x0C
    u8 flag;            // 0x10
};

struct System {
    char pad00[0x0C];
    Manager* manager;  // 0x0C
};

extern "C" {
void fn_1_16963C(System* self, int value) {
    self->manager->flag = value;
}

void fn_1_169648(System* self, const BitStream* src) {
    BitStream* s = self->manager->stream;
    s->end = 0;
    s->pos = 0;
    if (src != 0)
        self->manager->stream->append(src);
}
}
