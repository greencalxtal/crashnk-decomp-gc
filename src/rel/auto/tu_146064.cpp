// main_rel unit .text 0x146064-0x1462E4
#include "rel/vv_mc_job.h"

extern "C" s32 fn_1_146064(McJob* self) {
    McFs* fs = self->owner->fs;
    u32 size = (MC_VF(fs, 0x54, u32, (void*))(fs) - 1) * 0x28 + 0x30;
    for (u32 i = 0; i < MC_VF(fs, 0x54, u32, (void*))(fs); i++) {
        size += MC_VF(fs, 0x58, u32, (void*, u32))(fs, i);
        if (MC_VF(fs, 0x5C, u8, (void*, u32))(fs, i) != 0) {
            size += 4;
        }
    }
    McObj* dev = self->owner->fs->dev;
    u32 rounded = MC_VF(dev, 0x9C, u32, (void*, u32))(dev, size);
    dev = self->owner->fs->dev;
    bool ok = size == MC_VF(dev, 0x4C, u32, (void*))(dev);
    if (!ok) {
        dev = self->owner->fs->dev;
        ok = rounded == MC_VF(dev, 0x4C, u32, (void*))(dev);
    }
    if (ok) {
        dev = self->owner->fs->dev;
        if (MC_VF(dev, 0x3C, u8, (void*))(dev) != 0) {
            McJob* a = McNewJob(self, &lbl_1_data_1C928);
            McJob* b = McNewJob(self, &lbl_1_data_1C914);
            McJob* n = McNewBranch(self, a, b);
            self->owner->job = n;
        } else {
            fn_1_14582C(self, 0);
        }
    } else {
        fn_1_1458E8(self, 0x12);
    }
    return 1;
}
