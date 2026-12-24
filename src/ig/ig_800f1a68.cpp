// Engine unit .text 0x800F1A68..0x800F1C84 (fn_800F1A68): meta field
// initialiser. Five meta fields (first..first+4) get a lazily cached value
// from the context's _34 object and an enable byte; the last one also gets
// the field-name/slot tables of the class (fn_80056738).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023E6B0;
extern char lbl_80214080[];
extern void* lbl_80241C30;
extern void* lbl_8023E780;
extern void* lbl_80241C48;
extern void* lbl_8023EBE0;
extern void* lbl_8023E698;
void* fn_800575B0(void* p);
}

/* Caches lbl_802329D0->_34 in `slot` on first use, then returns it. */
static void* cachedSlot(void** slot) {
    if (*slot == 0)
        *slot = fn_800575B0(lbl_802329D0->_34);
    return *slot;
}

/* Field `index` takes the cached slot value and its enable byte at +0x34. */
static void setSlot(igMetaObject* meta, igS32 index, void** slot) {
    char* field = (char*)fn_80056674(meta, index);
    *(void**)(field + 0x38) = cachedSlot(slot);
    *(igU8*)(field + 0x34) = 1;
}

extern "C" void fn_800F1A68(void) {
    igMetaObject* meta = lbl_8023E6B0;
    igS32 first = fn_80056B18(meta);
    char* data = lbl_80214080;
    fn_800566BC(meta, data + 0x2C, 5);
    setSlot(meta, first, &lbl_80241C30);
    setSlot(meta, first + 1, &lbl_8023E780);
    setSlot(meta, first + 2, &lbl_80241C48);
    setSlot(meta, first + 3, &lbl_8023EBE0);
    setSlot(meta, first + 4, &lbl_8023E698);
    fn_80056738(meta, data + 0x8C, data + 0xA0, data + 0xB4, first);
}
