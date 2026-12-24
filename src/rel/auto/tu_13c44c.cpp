// main_rel unit .text 0x13C44C-0x13C878
//
// Path prefix/suffix setters and full path construction. +0x38C holds the
// separator string, +0x20C the current directory.

#include "vvfs.h"

extern "C" char lbl_1_data_1AF90[];
extern "C" char lbl_1_data_1AF9C[];
extern "C" void fn_80082384(char* path);

extern "C" int fn_1_13C44C(void* self, const char* str) {
    if (str == 0 || strlen(str) + 1 >= 0x80) {
        ((VVFs*)self)->error = 1;
        return 0;
    }
    strcpy(((VVFs*)self)->prefix, str);
    return 1;
}

extern "C" int fn_1_13C4B8(void* self, const char* str) {
    if (str == 0 || strlen(str) + 1 >= 0x80)
        return 0;
    strcpy(((VVFs*)self)->suffix, str);
    return 1;
}


extern "C" int fn_1_13C51C(void* self, const char* path, char* out, int size, u8 bare, u8 keepRoot) {
    if (path == 0 || out == 0) {
        ((VVFs*)self)->error = 0xC9;
        return 0;
    }
    char cwd[0xA0];
    char name[0xA0];
    strcpy(cwd, ((VVFs*)self)->cwd);
    strcpy(name, path);
    fn_80082384(name);
    fn_1_13C878(self, name);
    char* sep = ((VVFs*)self)->sep;
    if (name[0] == *sep && name[1] == *sep)
        strcpy(name, name + 2);
    char* found = strstr(name, lbl_1_data_1AF9C);
    if (found != 0)
        strcpy(name, found + 1);
    if (name[0] == '.' && name[1] == '.') {
        if (name[2] == *sep)
            strcpy(name, name + 3);
        else
            strcpy(name, name + 2);
        unsigned long last = strlen(cwd) - 1;
        if (last != 0 && cwd[last] == *sep)
            cwd[last] = 0;
        char* up = strstr(cwd, sep);
        if (up != 0) {
            char* next;
            while ((next = strstr(up + 1, sep)) != 0)
                up = next;
            up[1] = 0;
        }
    }
    if (name[0] == '.')
        strcpy(name, name + 2);
    if (bare && strlen(name) != 0 && name[strlen(name) - 1] != *sep)
        strcat(name, sep);
    int total = 0;
    if (!bare) {
        total = strlen(((VVFs*)self)->vC4());
        total += strlen(((VVFs*)self)->vC8());
    }
    if (name[0] != *sep)
        total += strlen(cwd);
    total += strlen(name);
    if (total >= size) {
        ((VVFs*)self)->error = 0xC9;
        return 0;
    }
    if (!bare)
        strcpy(out, ((VVFs*)self)->vC4());
    else
        strcpy(out, lbl_1_data_1AF90);
    if (name[0] != *sep) {
        if (keepRoot)
            strcat(out, cwd);
        else if (strlen(cwd) > 1)
            strcat(out, cwd + 1);
        strcat(out, name);
    } else {
        strcat(out, name);
    }
    if (!bare)
        strcat(out, ((VVFs*)self)->vC8());
    return 1;
}
