// main_rel unit .text 0x13C008-0x13C0E8
//
// Size of a named file: resolve, open, query, close.

#include "vvfs.h"

extern "C" int fn_1_13C008(void* self, const char* name) {
    if (name == 0) {
        ((VVFs*)self)->error = 3;
        return 0;
    }
    char buf[0xA0];
    if (((VVFs*)self)->vCC(name, buf, 0xA0, 0, 1) == 0)
        return 0;
    void* file = ((VVFs*)self)->v14(buf, 1);
    if (file == 0)
        return 0;
    int size = ((VVFs*)self)->v3C(file);
    ((VVFs*)self)->v38(file);
    return size;
}
