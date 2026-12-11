// Engine unit .text 0x8006684C..0x800668E4: formats a 16-bit value and hashes
// it through the engine string table (1 function). The table object is created
// lazily; the hash is stored through the out pointer.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

extern "C" {
// MSL's sprintf has C linkage; include/stdio.h declares it without extern "C",
// which would ask the linker for a mangled C++ name.
int sprintf(char* s, const char* format, ...);
extern char lbl_801FBF18[];
extern void* lbl_802333A8;

void* fn_80046988(igS32 size);
void* fn_8004679C();
igS32 fn_800468DC(void* table, char* s);
}

// r4 is the field (unused): the value pointer comes in r5.
extern "C" void fn_8006684C(igS32* out, void* field, igS16* value) {
    char buf[0x400];
    sprintf(buf, lbl_801FBF18, *value);
    if (!lbl_802333A8) {
        void* p = fn_80046988(0x10);
        if (p)
            p = fn_8004679C();
        lbl_802333A8 = p;
    }
    *out = fn_800468DC(lbl_802333A8, buf);
}
