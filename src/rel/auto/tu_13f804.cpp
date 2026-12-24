// main_rel unit .text 0x13F804-0x13FB60
//
// Disc check, and save of a table file through the I/O callbacks at
// lbl_1_bss_48C10+0x9C (open, close, -, write).

#include "vvfs.h"

extern "C" {
extern char lbl_1_bss_48C10[];
int DVDCheckDisk(void);
}

extern "C" u8 fn_1_13F804() {
    return DVDCheckDisk() != 0;
}

struct VVIoOps {
    int (*open)(const char* name, int mode);
    void (*close)(int* handle);
    void* _08;
    int (*write)(int handle, const void* data, int size);
};

struct VVTriple {
    int a, b, c;
};

struct VVNamed {
    char name[0x40];
    int a, b;
};

extern "C" int fn_1_13F830() {
    char* base = lbl_1_bss_48C10;
    VVIoOps* ops = (VVIoOps*)(base + 0x9C);
    int handle = ops->open(base + 0xB0, 1);
    if (handle == -1)
        return 4;
    int tmp = 0x8008;
    if (ops->write(handle, &tmp, 4) == 0)
        return 4;
    tmp = I32(base, 0xC);
    if (ops->write(handle, &tmp, 4) == 0)
        return 4;
    tmp = I32(base, 0x10);
    if (ops->write(handle, &tmp, 4) == 0)
        return 4;
    tmp = I32(base, 0x14);
    if (ops->write(handle, &tmp, 4) == 0)
        return 4;
    for (tmp = 0; (unsigned int)tmp < U32(base, 0x10); tmp++) {
        VVTriple entry = (*(VVTriple**)(base + 0x34))[tmp];
        if (ops->write(handle, &entry, 0xC) == 0)
            return 4;
    }
    for (tmp = 0; (unsigned int)tmp < U32(base, 0x10); tmp++) {
        if (ops->write(handle, *(int**)(base + 0x38) + tmp, 4) == 0)
            return 4;
    }
    for (tmp = 0; (unsigned int)tmp < U32(base, 0x14); tmp++) {
        VVTriple entry = (*(VVTriple**)(base + 0x2C))[tmp];
        if (ops->write(handle, &entry, 0xC) == 0)
            return 4;
    }
    for (tmp = 0; (unsigned int)tmp < U32(base, 0x14); tmp++) {
        VVNamed entry;
        VVNamed* source = *(VVNamed**)(base + 0x30) + tmp;
        strcpy(entry.name, source->name);
        source = *(VVNamed**)(base + 0x30) + tmp;
        entry.a = source->a;
        entry.b = source->b;
        if (ops->write(handle, &entry, 0x48) == 0)
            return 4;
    }
    ops->close(&handle);
    *(u8*)(base + 0x40) = 0;
    return 0;
}
