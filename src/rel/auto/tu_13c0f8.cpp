// main_rel unit .text 0x13C0F8-0x13C1C4
//
// Create a path one directory at a time through virtual slot 0x68.

#include "vvfs.h"

extern "C" char lbl_1_data_1AF94[];

extern "C" int fn_1_13C0F8(void* self, const char* path) {
    char buf[0x81];
    fn_1_13A368(buf, path, 0x81);
    char* slash = strchr(buf, '/');
    if (slash == 0) {
        ((VVFs*)self)->v68(path);
    } else {
        strcat(buf, lbl_1_data_1AF94);
        while (slash != 0) {
            *slash = 0;
            ((VVFs*)self)->v68(buf);
            *slash = '/';
            slash = strchr(slash + 1, '/');
        }
    }
    return 1;
}
