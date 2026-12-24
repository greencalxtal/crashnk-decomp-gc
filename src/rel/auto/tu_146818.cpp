// main_rel unit .text 0x146818-0x1469B0
#include "rel/vv_mc_job.h"

extern "C" s32 fn_1_146818(McJob* self) {
    char name[0x30];
    McFs* fs = self->owner->fs;
    MC_VF(fs, 0x6C, void, (void*, char*, s32))(fs, name, 0x21);
    McObj* dev = self->owner->fs->dev;
    if (MC_VF(dev, 0x30, u8, (void*, char*))(dev, name) != 0) {
        McJob* a = McNewJob(self, &lbl_1_data_1C928);
        McJob* b = McNewJob(self, &lbl_1_data_1C914);
        McJob* n = McNewBranch(self, a, b);
        self->owner->job = n;
    } else {
        fn_1_14582C(self, 0);
    }
    return 1;
}
