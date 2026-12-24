// main_rel unit .text 0x13F0E8-0x13F298
//
// DVD file slot: unsupported write, seek, tell, end-of-file. Size is at
// +0x38, position at +0x40, state at +0x50.

#include "vvfs.h"

extern "C" int fn_1_13F0E8(void* self) {
    fn_1_13BC68(self, 7);
    return 0;
}

// origin: 1 = start, 2 = current, 3 = end; 0 is rejected.
extern "C" int fn_1_13F110(void* self, void** file, int origin, unsigned int offset) {
    if (file == 0 || *file != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    if (I32(file, 0x50) != 0) {
        fn_1_13BC68(self, 0x66);
        return 0;
    }
    switch (origin) {
    case 0:
        return 0;
    case 2:
        offset += U32(file, 0x40);
        break;
    case 3:
        offset = U32(file, 0x38) - offset;
        break;
    }
    if (offset > U32(file, 0x38))
        return 0;
    U32(file, 0x40) = offset;
    return 1;
}

extern "C" unsigned int fn_1_13F1C8(void* self, void** file) {
    if (file == 0 || *file != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    if (I32(file, 0x50) != 0) {
        fn_1_13BC68(self, 0x66);
        return 0;
    }
    return U32(file, 0x40);
}

extern "C" int fn_1_13F228(void* self, void** file) {
    if (file == 0 || *file != self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    if (I32(file, 0x50) != 0) {
        fn_1_13BC68(self, 0x66);
        return 0;
    }
    return U32(file, 0x40) >= U32(file, 0x38) ? 1 : 0;
}
