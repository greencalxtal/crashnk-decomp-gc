// main_rel unit .text 0x148094-0x1485C0
#include "rel/vv_mc_job.h"

extern "C" {
extern char lbl_1_data_1CA1C;
}

// McFs seen as a class: vtable pointer at +4, count at 0x54
struct McFsView {
    u32 f0;
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual u32 count();
    virtual u32 entrySize(u32 i);
    virtual u8 entryHasCrc(u32 i);
};

extern "C" s32 fn_1_148094(McJob* self) {
    McFs* fs = self->owner->fs;
    McFsView* view = (McFsView*)fs;
    u32 size = (view->count() - 1) * 0x28 + 0x30;
    for (u32 i = 0; i < view->count(); i++) {
        size += view->entrySize(i);
        if (view->entryHasCrc(i) != 0) {
            size += 4;
        }
    }
    McObj* dev = self->owner->fs->dev;
    u32 rounded = MC_VF(dev, 0x9C, u32, (void*, u32))(dev, size);
    dev = self->owner->fs->dev;
    if (size != MC_VF(dev, 0x4C, u32, (void*))(dev)) {
        dev = self->owner->fs->dev;
        if (rounded != MC_VF(dev, 0x4C, u32, (void*))(dev)) {
            fn_1_1458E8(self, 0x12);
            return 1;
        }
    }
    u32* header = (u32*)fs->f44;
    if (header[0] != 0xFACEBEAD || header[1] != view->count()) {
        fn_1_1458E8(self, 0x12);
        return 1;
    }
    if (view->count() > 1) {
        u32 bytes = (view->count() - 1) * 0x28;
        dev = self->owner->fs->dev;
        if (MC_VF(dev, 0x40, u8, (void*, void*, u32))(dev, (char*)header + 0x30, bytes) != 0) {
            fs->f20 = 0;
            McJob* a = McNewJob2(self, &lbl_1_data_1CA30);
            McJob* b = McNewJob2(self, &lbl_1_data_1C900);
            McJob* n = McNewBranch(self, a, b);
            self->owner->job = n;
        } else {
            fn_1_1458E8(self, 0);
        }
    } else {
        fs->f20 = 0;
        McJob* n = McNewJob2(self, &lbl_1_data_1CA30);
        self->owner->job = n;
    }
    return 1;
}

extern "C" s32 fn_1_14842C(McJob* self) {
    McFs* fs = self->owner->fs;
    McObj* dev = fs->dev;
    if (MC_VF(dev, 0x40, u8, (void*, void*, u32))(dev, fs->f44, 0x30) != 0) {
        McJob* a = McNewJob2(self, &lbl_1_data_1CA1C);
        McJob* b = McNewJob2(self, &lbl_1_data_1C900);
        McJob* n = McNewBranch(self, a, b);
        self->owner->job = n;
    } else {
        fn_1_14582C(self, 0);
    }
    return 1;
}
