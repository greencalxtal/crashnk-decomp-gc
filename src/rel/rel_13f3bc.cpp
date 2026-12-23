// REL unit .text 0x13F3BC..0x13F470 (inside auto/tu_13f2a0): validate a file
// object against its handle and map its state word to a result code.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The result codes are retail constants:
//   no handle / wrong object -> fn_1_13BC68(self, 3), 0
//   *handle == 0             -> 5
//   state 0 -> 1, 1 -> 0, 2 -> 2, 3 -> 3, 4 -> 4, other -> 1

struct VVFile {
    char _00[0x50];
    int state;  // 0x50
};

extern "C" {
void fn_1_13BC68(VVFile* self, int code);
int fn_1_13F3BC(VVFile* self, int* handle);
}

extern "C" int fn_1_13F3BC(VVFile* self, int* handle) {
    if (handle == 0) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    if (*handle == 0)
        return 5;
    if (*handle != (int)self) {
        fn_1_13BC68(self, 3);
        return 0;
    }
    switch (*(int*)((char*)handle + 0x50)) {
    case 0:
        return 1;
    case 1:
        return 0;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    default:
        return 1;
    }
}
