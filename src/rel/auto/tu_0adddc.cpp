// main_rel unit .text 0xADDDC-0xADE3C
// Calls fn_80166C24(*self, items[i]) for each of the table's count entries.
#include "global.h"

extern "C" void fn_80166C24(void* a, void* b);

struct Table {
    u8 pad0[0x8];
    s32 count;
    u8 pad1[4];
    void** items;
};

extern "C" void fn_1_ADDDC(void** self, Table* table) {
    s32 i;
    for (i = 0; i < table->count; i++) {
        fn_80166C24(*self, table->items[i]);
    }
}
