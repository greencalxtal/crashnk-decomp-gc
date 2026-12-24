// main_rel unit .text 0x145C10-0x145CD4
#include "rel/vv_mc_job.h"

extern "C" s32 fn_1_145C10(McJob* self) {
    McObj* dev = self->owner->fs->dev;
    s32 r = MC_VF(dev, 0x78, s32, (void*))(dev);
    if (r == -1) {
        McObj* ok = (McObj*)self->f10;
        MC_VF(ok, 0xC, void, (void*))(ok);
        dev = self->owner->fs->dev;
        u32 err = MC_VF(dev, 0x80, u32, (void*))(dev);
        self->owner->fs->f34 = err;
        self->owner->job = self->f14;
    } else if (r == 0) {
        self->owner->job = self->f10;
        McObj* fail = (McObj*)self->f14;
        MC_VF(fail, 0xC, void, (void*))(fail);
    }
    return 1;
}
