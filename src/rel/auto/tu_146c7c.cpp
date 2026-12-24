// main_rel unit .text 0x146C7C-0x146DF8
#include "rel/vv_mc_job.h"

extern "C" s32 fn_1_146C7C(McJob* self) {
    McFs* fs = self->owner->fs;
    McObj* dev = fs->dev;
    if (MC_VF(dev, 0x58, u8, (void*, u32, u32))(dev, fs->f2c, fs->f30) != 0) {
        McJob* a = McNewJob(self, &lbl_1_data_1C928);
        McJob* b = McNewJob(self, &lbl_1_data_1C914);
        McJob* n = McNewBranch(self, a, b);
        self->owner->job = n;
    } else {
        fn_1_14582C(self, 0);
    }
    return 1;
}
