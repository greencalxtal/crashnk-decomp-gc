// Engine unit .text 0x8003D6D4..0x8003D7A0: field initialiser of igGamecubeSemaphore.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_meta_class.h"

extern "C" igMetaObject* lbl_80233050;
extern "C" char lbl_801F68A8[];
extern "C" void fn_80071A18(char* field, igS32 value);
extern "C" void fn_8003D7A0();

extern "C" void fn_8003D6D4() {
    char* data = lbl_801F68A8;
    igMetaObject* meta = lbl_80233050;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x14, 4);
    fn_80071A18((char*)fn_80056674(meta, first), 1);
    fn_80071A18((char*)fn_80056674(meta, first + 1), 1);
    char* field = (char*)fn_80056674(meta, first + 3);
    *(igU16*)(field + 0x14) = 0xC;
    fn_80056738(meta, data + 0x50, data + 0x60, data + 0x70, first);
    *(void**)((char*)lbl_80233050 + 0x40) = (void*)fn_8003D7A0;
}
