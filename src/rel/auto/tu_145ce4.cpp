// main_rel unit .text 0x145CE4-0x145E44
#include "rel/vv_mc_job.h"

extern "C" s32 fn_1_145CE4(McJob* self) {
    McFs* fs = self->owner->fs;
    u32 err = fs->f34;
    if (err == 0) {
        McObj* dev = fs->dev;
        err = MC_VF(dev, 0x80, u32, (void*))(dev);
    }
    self->owner->fs->f34 = err;
    McJob* n = McNewJob(self, &lbl_1_data_1C914);
    self->owner->job = n;
    fs = self->owner->fs;
    s32 code = fs->f34;
    switch (code) {
    case 6:
    case 9:
    case 10:
        break;
    default: {
        McObj* dev = fs->dev;
        u32 saved = MC_VF(dev, 0x74, u32, (void*))(dev);
        dev = self->owner->fs->dev;
        MC_VF(dev, 0x70, void, (void*, u32))(dev, 0);
        dev = self->owner->fs->dev;
        MC_VF(dev, 0x3C, void, (void*))(dev);
        dev = self->owner->fs->dev;
        MC_VF(dev, 0x70, void, (void*, u32))(dev, saved);
    }
    }
    return 2;
}
