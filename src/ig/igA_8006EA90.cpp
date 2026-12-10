// Engine unit .text 0x8006EA90..0x8006EB0C: duplicates a string through the
// object's allocator, with a default empty string (1 function, equivalent in
// docs/EQUIVALENT.md).
#include "ig/ig_object.h"

// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

extern "C" {
extern char lbl_801FCD64[];
int strlen(const char*);
char* strcpy(char*, const char*);
}

extern "C" igS32 fn_8006EA90(void** arg0, const char* arg1) {
    const char* src = arg1;
    if (src == 0)
        src = lbl_801FCD64;
    igS32 size = strlen(src) + 1;
    char* dst =
        (char*)((void* (*)(void**, igS32))(*(void***)*arg0)[0x10 / 4])(arg0, size);
    if (dst != 0)
        strcpy(dst, src);
    return (igS32)dst;
}
