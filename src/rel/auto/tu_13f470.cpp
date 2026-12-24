// main_rel unit .text 0x13F470-0x13F77C
//
// Copy a file between two devices, probe that a file opens, and fill a
// default info block.

#include "vvfs.h"


extern "C" int fn_1_13F470(void* self, const char* src, const char* dst, void* other) {
    if (src == 0 || dst == 0) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    if (other == 0) {
        fn_1_13BC68(self, 7);
        return 0;
    }
    void* dirSelf = ((VVFs*)self)->v9C();
    void* dirOther = ((VVFs*)other)->v9C();
    void* in = ((VVFs*)self)->v14(src, 1);
    void* out = ((VVFs*)other)->v14(dst, 2);
    int ok = 0;
    if (in != 0 && out != 0) {
        int readTotal = 0;
        int writeTotal = 0;
        int n;
        while ((n = ((VVFs*)self)->v18(in, *(void**)STR(in, 0x4C), 0x800)) != 0) {
            readTotal += n;
            writeTotal += ((VVFs*)other)->v1C(out, *(void**)STR(in, 0x4C), n);
        }
        ok = writeTotal == readTotal;
    }
    if (out != 0)
        ((VVFs*)other)->v38(out);
    if (in != 0)
        ((VVFs*)self)->v38(in);
    ((VVFs*)other)->v98(dirOther);
    ((VVFs*)self)->v98(dirSelf);
    return ok;
}

extern "C" int fn_1_13F648(void* self, const char* name, u8* out) {
    if (name == 0 || out == 0) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    char buf[0xA0];
    if (((VVFs*)self)->vCC(name, buf, 0xA0, 0, 1) == 0)
        return 0;
    void* file = ((VVFs*)self)->v14(name, 1);
    if (file != 0)
        ((VVFs*)self)->v38(file);
    else
        return 0;
    out[4] = 0;
    out[2] = 0;
    out[1] = 0;
    out[3] = 0;
    out[0] = 1;
    return 1;
}

extern "C" int fn_1_13F734(void* self, int* info) {
    info[0] = -1;
    info[1] = -1;
    info[2] = -1;
    info[3] = -1;
    info[4] = 4;
    info[5] = -1;
    info[6] = 0x20;
    info[9] = -1;
    info[8] = -1;
    info[11] = -1;
    info[10] = -1;
    info[13] = -1;
    info[12] = -1;
    return 1;
}
