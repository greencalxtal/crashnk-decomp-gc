// Field registration of the meta object lbl_80233030, .text 0x8003C908-0x8003C9AC.
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);
void fn_80045A94(void* field, igS32 value);
extern void* lbl_80233030;
extern char lbl_801F6590[];
}

struct Table {
    char _00[0x14];
    void* creators[4];
    char _24[0x54 - 0x24];
    char* names[4];
    void* slots[4];
    igU32 offsets[1];
};

extern "C" void fn_8003C908() {
    void* meta = lbl_80233030;
    Table* table = (Table*)lbl_801F6590;
    igS32 index = fn_80056B18(meta);

    fn_800566BC(meta, table->creators, 4);
    fn_80045A94(fn_80056674(meta, index), 0x8000);
    void* f = fn_80056674(meta, index + 1);
    *(igU16*)((igU8*)f + 0x14) = 4;
    fn_80056738(meta, table->names, table->slots, table->offsets, index);
}
