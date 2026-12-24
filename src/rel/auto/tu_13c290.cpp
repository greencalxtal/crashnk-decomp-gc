// main_rel unit .text 0x13C290-0x13C444
//
// Current directory (+0x20C) and search path list (+0xC) setters.

#include "vvfs.h"

extern "C" char lbl_1_data_1AF90[];
extern "C" char lbl_1_data_1AF98[];

extern "C" int fn_1_13C290(void* self, const char* name) {
    char buf[0x80];
    if (((VVFs*)self)->vCC(name, buf, 0x80, 1, 1) != 0) {
        strcpy(((VVFs*)self)->cwd, buf);
        return 1;
    }
    return 0;
}

extern "C" int fn_1_13C2F8(void* self, const char* path) {
    unsigned long len = strlen(((VVFs*)self)->paths);
    if (strlen(path) + (len + 1) >= 0x200) {
        ((VVFs*)self)->error = 1;
        return 0;
    }
    strcat(((VVFs*)self)->paths, path);
    if (*STR(self, 0xB + strlen(((VVFs*)self)->paths)) != ';' && strlen(((VVFs*)self)->paths) != 0)
        strcat(((VVFs*)self)->paths, lbl_1_data_1AF98);
    fn_1_13C878(self, ((VVFs*)self)->paths);
    return 1;
}

extern "C" int fn_1_13C3B4(void* self, const char* path) {
    if (path == 0) {
        strcpy(((VVFs*)self)->paths, lbl_1_data_1AF90);
        return 1;
    }
    if (strlen(path) + 1 >= 0x200) {
        ((VVFs*)self)->error = 1;
        return 0;
    }
    strcpy(((VVFs*)self)->paths, path);
    fn_1_13C878(self, ((VVFs*)self)->paths);
    return 1;
}
