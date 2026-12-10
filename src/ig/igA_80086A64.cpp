// Engine unit .text 0x80086A64..0x80086B00: registration of the
// igAlphaFunctionAttr engine class (retail fn_80086A64, 1 function): its two
// field creators, one field whose +0x34 slot takes fn_800C81AC, and the field
// name/slot/offset tables. Reconstructed from the retail disassembly; every
// call's arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80239270;
extern char lbl_801FE928[];
void fn_80031D30(igMetaField* field, void* arg);
void fn_800C81AC();
}

extern "C" void fn_80086A64() {
    igMetaObject* meta = lbl_80239270;
    char* base = lbl_801FE928;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 2);
    igMetaField* field = fn_80056674(meta, n);
    fn_80031D30(field, base + 0x48);
    *(void**)((char*)field + 0x34) = (void*)fn_800C81AC;
    fn_80056738(meta, base + 0x30, base + 0x38, base + 0x40, n);
}
