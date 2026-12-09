// REL unit .text 0x1D67A8..0x1D6858 (GUI list walk, from tu_1d634c).
//
// Validates one item through fn_8005A5AC, sums three counts of the item and
// forwards every element of its list to fn_80136080. Returns 0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Item;

struct ItemList {
    u8 pad00[0x10];
    Item** items;                   // 0x10
};

struct Validated {
    u8 pad00[0x1C];
    ItemList* list;                 // 0x1C
    u8 pad20[0xC];
    s32 countA;                     // 0x2C
    s32 countB;                     // 0x30
    s32 countC;                     // 0x34
};

extern void* lbl_1_bss_53260;

extern "C" {
bool fn_8005A5AC(Item* item, void* filter);
void fn_1_1DA200();
void fn_80136080(void* self, Item* item);

s32 fn_1_1D67A8(void* self, Item* arg) {
    Validated* item;
    if (arg != 0 && fn_8005A5AC(arg, lbl_1_bss_53260)) {
        item = (Validated*)arg;
    } else {
        item = 0;
    }
    fn_1_1DA200();
    s32 i;
    s32 count = item->countC + item->countA + item->countB;
    fn_1_1DA200();
    for (i = 0; i < count; i++) {
        fn_80136080(self, item->list->items[i]);
    }
    return 0;
}
}
