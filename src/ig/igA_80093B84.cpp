// Engine unit .text 0x80093B84..0x80093C80: registers one matrix field of a
// meta class with an identity default and installs a handler (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239590;
extern char lbl_80201EB0[];
extern igF32 lbl_801E6F48;
extern igF32 lbl_801E6F4C;
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800A9634(void* field, igF32* m, igF32* a, igF32* b);
void fn_80056B24(void* handler);
void fn_80093CA0();
}

extern "C" void fn_80093B84() {
    igMetaObject* meta = lbl_80239590;
    char* const base = lbl_80201EB0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 1);
    void* field = fn_80056674(meta, n);
    igF32 m[16] = { 1.0f, 0.0f, 0.0f, 0.0f,
                  0.0f, 1.0f, 0.0f, 0.0f,
                  0.0f, 0.0f, 1.0f, 0.0f,
                  0.0f, 0.0f, 0.0f, 1.0f };
    fn_800A9634(field, m, &lbl_801E6F4C, &lbl_801E6F48);
    fn_80056738(meta, base + 0x20, base + 0x24, base + 0x28, n);
    fn_80056B24((void*)fn_80093CA0);
}
