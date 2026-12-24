// main_rel unit .text 0x147238-0x148094
#include "rel/vv_mc_job.h"

extern "C" s32 fn_8003D81C(const void* a, const void* b);

inline void McSetNext(McJob* self, void* vt) {
    McJob* n = McNewJob2(self, vt);
    self->owner->job = n;
}

extern "C" s32 fn_1_147238(McJob* self) {
    McFs* fs = self->owner->fs;
    void* buf;
    u32 len;
    if (MC_VF(fs, 0x7C, u8, (void*, u32, void**, u32*))(fs, fs->f20, &buf, &len) != 0) {
        if (buf == 0 || len == 0) {
            fn_1_1458E8(self, 0x12);
            return 1;
        }
        McObj* dev = self->owner->fs->dev;
        if (MC_VF(dev, 0x40, u8, (void*, void*, u32))(dev, buf, len) != 0) {
            McJob* a = McNewJob2(self, &lbl_1_data_1CA6C);
            McJob* b = McNewJob2(self, &lbl_1_data_1C900);
            McJob* n = McNewBranch(self, a, b);
            self->owner->job = n;
        } else {
            fn_1_1458E8(self, 0);
        }
    } else {
        fs->f20++;
        McSetNext(self, &lbl_1_data_1CA30);
    }
    return 1;
}

extern "C" s32 fn_1_147494(McJob* self) {
    McFs* fs = self->owner->fs;
    char* table = fs->f44;
    u32 count = MC_VF(fs, 0x54, u32, (void*))(fs);
    if (fs->f24 != *(u32*)(table + (count - 1) * 0x28 + 0x30)) {
        fn_1_1458E8(self, 0x12);
        return 1;
    }
    if (MC_VF(fs, 0x60, u8, (void*, u32))(fs, fs->f20) == 0) {
        fs->f20++;
        McSetNext(self, &lbl_1_data_1CA30);
        return 1;
    }
    McFs* cur = self->owner->fs;
    if (MC_VF(cur, 0x74, u8, (void*, u32, s32))(cur, cur->f20, 0) == 0) {
        fs->f20++;
        McSetNext(self, &lbl_1_data_1CA30);
        return 1;
    }
    McObj* dev = self->owner->fs->dev;
    u32 arg = *(u32*)(fs->f44 + fs->f20 * 0x28 + 0x2C);
    if (MC_VF(dev, 0x48, u8, (void*, s32, u32))(dev, 1, arg) != 0) {
        McJob* a = McNewJob2(self, &lbl_1_data_1CA6C);
        McJob* b = McNewJob2(self, &lbl_1_data_1C900);
        McJob* n = McNewBranch(self, a, b);
        self->owner->job = n;
    } else {
        fn_1_1458E8(self, 0);
    }
    return 1;
}

extern "C" s32 fn_1_1477BC(McJob* self) {
    McFs* fs = self->owner->fs;
    u32 len = fs->f28;
    char* buf = 0;
    if (len == 0) {
        if (MC_VF(fs, 0x7C, u8, (void*, u32, char**, u32*))(fs, fs->f20, &buf, &len) == 0) {
            McObj* dev = self->owner->fs->dev;
            fs->f24 = MC_VF(dev, 0x64, u32, (void*))(dev);
            dev = self->owner->fs->dev;
            char* table = fs->f44;
            u32 count = MC_VF(fs, 0x54, u32, (void*))(fs);
            if (MC_VF(dev, 0x40, u8, (void*, void*, u32))(dev, table + (count - 1) * 0x28 + 0x30, 4) != 0) {
                McJob* a = McNewJob2(self, &lbl_1_data_1CA58);
                McJob* b = McNewJob2(self, &lbl_1_data_1C900);
                McJob* n = McNewBranch(self, a, b);
                self->owner->job = n;
            } else {
                fn_1_1458E8(self, 0);
            }
            return 1;
        }
        if (buf == 0 || len == 0) {
            fn_1_1458E8(self, 0x12);
            return 1;
        }
    }
    u32 n;
    if (MC_VF(fs, 0x60, u8, (void*, u32))(fs, fs->f20) != 0) {
        char* table = fs->f44;
        u32 count = MC_VF(fs, 0x54, u32, (void*))(fs);
        buf = table + (count - 1) * 0x28 + 0x30;
        u32 total = fs->f48;
        count = MC_VF(fs, 0x54, u32, (void*))(fs);
        if (len >= total - 0x30 - (count - 1) * 0x28) {
            total = fs->f48;
            count = MC_VF(fs, 0x54, u32, (void*))(fs);
            n = total - 0x30 - (count - 1) * 0x28;
        } else {
            n = len;
        }
        len -= n;
        fs->f28 = len;
    } else {
        n = len;
        fs->f28 = 0;
    }
    McObj* dev = self->owner->fs->dev;
    if (MC_VF(dev, 0x40, u8, (void*, void*, u32))(dev, buf, n) != 0) {
        McJob* a = McNewJob2(self, &lbl_1_data_1CA44);
        McJob* b = McNewJob2(self, &lbl_1_data_1C900);
        McJob* n = McNewBranch(self, a, b);
        self->owner->job = n;
    } else {
        fn_1_1458E8(self, 0);
    }
    return 1;
}

extern "C" s32 fn_1_147C40(McJob* self) {
    McFs* fs = self->owner->fs;
    u32 i = fs->f20;
    u8 flag = 0;
    for (; i < MC_VF(fs, 0x54, u32, (void*))(fs); i++) {
        flag = 0;
        if (fs->f16 != 0 && MC_VF(fs, 0x5C, u8, (void*, u32))(fs, i) != 0) {
            flag = 1;
        }
        if (MC_VF(fs, 0x74, u8, (void*, u32, u8))(fs, i, flag) != 0) {
            break;
        }
    }
    if (i >= MC_VF(fs, 0x54, u32, (void*))(fs)) {
        McSetNext(self, &lbl_1_data_1CA80);
        return 1;
    }
    char name[0x30];
    char* table = fs->f44;
    MC_VF(fs, 0x68, void, (void*, u32, char*, s32))(fs, i, name, 0x21);
    if (fn_8003D81C(name, table + i * 0x28 + 8) != 0) {
        fn_1_1458E8(self, 0x12);
        return 1;
    }
    McObj* dev = self->owner->fs->dev;
    u32 arg = *(u32*)(table + i * 0x28 + 0x2C);
    if (MC_VF(dev, 0x48, u8, (void*, s32, u32))(dev, 1, arg) == 0) {
        fn_1_1458E8(self, 0);
        return 1;
    }
    fs->f20 = i;
    if (flag != 0) {
        dev = self->owner->fs->dev;
        MC_VF(dev, 0x68, void, (void*))(dev);
        fs->f28 = 0;
        McJob* a = McNewJob2(self, &lbl_1_data_1CA44);
        McJob* b = McNewJob2(self, &lbl_1_data_1C900);
        McJob* n = McNewBranch(self, a, b);
        self->owner->job = n;
    } else {
        McJob* a = McNewJob2(self, &lbl_1_data_1CA6C);
        McJob* b = McNewJob2(self, &lbl_1_data_1C900);
        McJob* n = McNewBranch(self, a, b);
        self->owner->job = n;
    }
    return 1;
}
