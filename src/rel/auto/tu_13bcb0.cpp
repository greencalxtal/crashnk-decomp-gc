// main_rel unit .text 0x13BCB0-0x13BF18
//
// Base device line read (CR/LF aware) and string write.

#include "vvfs.h"

extern "C" char* fn_1_13BCB0(void* self, void** file, char* buf, int size) {
    if (file == 0 || buf == 0 || size == 0 || *file != self) {
        ((VVFs*)self)->error = 3;
        return 0;
    }
    int state = ((VVFs*)self)->v44(file);
    if (state == 0)
        return 0;
    if (state != 1) {
        ((VVFs*)self)->error = 0x66;
        return 0;
    }
    int n = ((VVFs*)self)->v18(file, buf, size);
    if (n != 0) {
        for (int i = 0; i < n; i++) {
            if (buf[i] == '\r' && buf[i + 1] == '\n') {
                buf[i] = '\n';
                buf[i + 1] = 0;
                ((VVFs*)self)->v28(file, 2, i - n + 2);
                return buf;
            }
            if (buf[i] == '\n') {
                buf[i + 1] = 0;
                ((VVFs*)self)->v28(file, 2, i - n + 1);
                return buf;
            }
            if ((unsigned int)i == (unsigned int)(n - 1)) {
                buf[i] = 0;
                return buf;
            }
        }
    }
    return buf;
}

extern "C" int fn_1_13BE4C(void* self, void** file, const char* str) {
    if (file == 0 || str == 0 || *file != self) {
        ((VVFs*)self)->error = 3;
        return 0;
    }
    int state = ((VVFs*)self)->v44(file);
    if (state == 0)
        return 0;
    if (state != 1) {
        ((VVFs*)self)->error = 0x66;
        return 0;
    }
    int written = ((VVFs*)self)->v1C(file, str, strlen(str));
    return written ? written : 0;
}
