// Engine unit .text 0x800564E0..0x80056588: interns a string into an object slot.
#include "ig/ig_object.h"

extern "C" void* lbl_802333A8;
extern "C" void* fn_80046988(igS32 size);
extern "C" void* fn_8004679C(void* memory);
extern "C" void* fn_800468DC(void* table, void* key);

extern "C" void fn_800564E0(void* self, void* key) {
    if (!lbl_802333A8) {
        void* table = fn_80046988(16);
        if (table)
            table = fn_8004679C(table);
        lbl_802333A8 = table;
    }
    void* value = fn_800468DC(lbl_802333A8, key);
    igStringRef* slot = (igStringRef*)((char*)self + 0x1C);
    if (slot->_p) {
        igStringHeader& header = *(igStringHeader*)(slot->_p - 8);
        if (--header.count == 0)
            fn_8006BD54(header.block, &header);
    }
    slot->_p = (char*)value;
}
