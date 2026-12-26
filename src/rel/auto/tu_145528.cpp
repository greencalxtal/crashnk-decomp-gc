// main_rel unit .text 0x145528-0x145B50
#include "rel/vv_mc_job.h"

extern "C" {
extern char lbl_1_data_1C834;
extern char lbl_1_data_1C86C;
void fn_80006E00(void* p);
}

struct McFile {
    McObj* f0;                  // 0x00 vtable at +0
    void** vt;                  // 0x04
    void* f8;
    McObj* fC;
    McObj* f10;
    u8 f14, f15, f16, f17, f18;
    u8 pad19[3];
    u32 f1C, f20, f24, f28, f2C, f30, f34;
    u8 f38;
    u8 pad39[3];
    u32 f3C;
    u8 f40;
    u8 pad41[3];
    u32 f44, f48, f4C, f50, f54, f58, f5C, f60, f64, f68;
};

extern "C" s32 fn_1_145528(McFile* self, u32 a, u32 b) {
    MC_VF(self, 0x8C, void, (void*))(self);
    self->f40 = 1;
    self->f44 = a;
    self->f48 = b;
    return 1;
}

extern "C" void fn_1_145584(McFile* self) {
    if (self->f40 != 0) {
        McObj* a = self->f0;
        ((void (*)(void*, u32))(*(void***)a)[0x2C / 4])(a, self->f44);
    }
    self->f44 = 0;
    self->f48 = 0;
}

extern "C" s32 fn_1_1455DC(McFile* self) {
    McObj* dev = (McObj*)self->f1C;
    return MC_VF(dev, 0xA0, s32, (void*, u32))(dev, self->f64);
}

extern "C" McFile* fn_1_145614(McFile* self, McObj* a) {
    self->f0 = a;
    self->vt = (void**)&lbl_1_data_1C834;
    self->f8 = 0;
    self->fC = 0;
    self->f10 = 0;
    self->vt = (void**)&lbl_1_data_1C86C;
    self->f14 = 0;
    self->f15 = 1;
    self->f16 = 1;
    self->f17 = 1;
    self->f18 = 0;
    self->f1C = 0;
    self->f50 = 0;
    self->f54 = 0;
    self->f58 = 0;
    self->f5C = 0;
    self->f60 = 0;
    self->f64 = 0;
    self->f68 = 0;
    self->f20 = 0;
    self->f24 = 0;
    self->f2C = 0;
    self->f30 = 0;
    self->f38 = 0;
    self->f3C = 0;
    self->f40 = 0;
    self->f44 = 0;
    self->f48 = 0;
    self->f4C = 1;
    MC_VF(self, 0x84, void, (void*, u32))(self, 0x400);
    self->f8 = self;
    return self;
}

inline void McFileBaseDtor(McFile* self) {
    self->vt = (void**)&lbl_1_data_1C834;
    McObj* a = self->fC;
    if (a != 0) {
        MC_VF(a, 0xC, void, (void*))(a);
    }
    McObj* b = self->f10;
    if (b != 0) {
        MC_VF(b, 0xC, void, (void*))(b);
    }
}

extern "C" McFile* fn_1_1456E8(McFile* self, s16 flag) {
    if (self != 0) {
        McFileBaseDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" McFile* fn_1_145778(McFile* self, s16 flag) {
    if (self != 0) {
        self->vt = (void**)&lbl_1_data_1C86C;
        MC_VF(self, 0x8C, void, (void*))(self);
        if (self != 0) {
            McFileBaseDtor(self);
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_14582C(McJob* self, u32 err) {
    if (err == 0) {
        McObj* dev = self->owner->fs->dev;
        err = MC_VF(dev, 0x80, u32, (void*))(dev);
    }
    self->owner->fs->f34 = err;
    McJob* n = McNewJob(self, &lbl_1_data_1C914);
    self->owner->job = n;
}

extern "C" void fn_1_1458E8(McJob* self, u32 err) {
    if (err == 0) {
        McObj* dev = self->owner->fs->dev;
        err = MC_VF(dev, 0x80, u32, (void*))(dev);
    }
    self->owner->fs->f34 = err;
    McJob* n = McNewJob2(self, &lbl_1_data_1C900);
    self->owner->job = n;
}

extern "C" void fn_1_1459B0(McJob* self) {
    McObj* dev = self->owner->fs->dev;
    u32 err = MC_VF(dev, 0x80, u32, (void*))(dev);
    self->owner->fs->f34 = err;
    McJob* n = McNewJob(self, &lbl_1_data_1C928);
    self->owner->job = n;
}

extern "C" u8 fn_1_145A60(McJob* self) {
    McFs* fs = self->owner->fs;
    if (fs->f17 != 0) {
        McObj* dev = fs->dev;
        switch (MC_VF(dev, 0x78, s32, (void*))(dev)) {
        case 0:
            dev = self->owner->fs->dev;
            if (MC_VF(dev, 0x60, u8, (void*))(dev) != 0) {
                break;
            }
            dev = self->owner->fs->dev;
            {
                u32 idle = MC_VF(dev, 0x80, u32, (void*))(dev);
                self->owner->fs->f34 = idle;
                return 0;
            }
        case -1: {
            dev = self->owner->fs->dev;
            u32 err = MC_VF(dev, 0x80, u32, (void*))(dev);
            self->owner->fs->f34 = err;
            return 0;
        }
        }
    }
    return 1;
}
