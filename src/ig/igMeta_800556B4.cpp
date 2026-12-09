// Engine unit .text 0x800556B4..0x80055740: lazy lookup table accessor.
#include "ig/ig_types.h"

extern "C" void* lbl_802333A8;
extern "C" void* fn_80046988(igS32 size);
extern "C" void* fn_8004679C(void* memory);
extern "C" void* fn_800468DC(void* table, void* key);

extern "C" void fn_800556B4(void** out, void* self) {
    void* key = *(void**)((char*)self + 0xC);
    void* value;
    if (!key) {
        value = 0;
    } else {
        if (!lbl_802333A8) {
            void* table = fn_80046988(16);
            if (table)
                table = fn_8004679C(table);
            lbl_802333A8 = table;
        }
        value = fn_800468DC(lbl_802333A8, key);
    }
    *out = value;
}
