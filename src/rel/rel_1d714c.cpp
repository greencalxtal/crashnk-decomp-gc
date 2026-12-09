// REL unit .text 0x1D714C..0x1D73FC (GUI list dispatch, from tu_1d634c).
//
// Two copies of the same routine (differing only in the two globals they
// read): pick the item at a global index from the owner's list, validate it
// through fn_8005A5AC, and dispatch it to the handler; if that fails, scan
// the rest of the list from another global index, dispatching every valid
// item and remembering the last index.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Item;

struct List {
    u8 pad00[8];
    s32 count;                      // 0x08
    u8 pad0C[4];
    Item** items;                   // 0x10
};

struct Owner {
    u8 pad00[0x1C];
    List* list;                     // 0x1C
};

struct Handler {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void dispatch(Item* item); // 0x58
};

extern s32 lbl_1_bss_5393C;
extern void* lbl_1_bss_531D0;
extern s32 lbl_1_bss_5361C;
extern s32 lbl_1_bss_53940;
extern void* lbl_1_bss_531CC;

extern "C" {
bool fn_8005A5AC(Item* item, void* filter);
void fn_1_1DA200();

void fn_1_1D714C(Owner* self, Handler* handler) {
    if (lbl_1_bss_5393C < (self->list ? self->list->count : 0)) {
        Item* item = self->list->items[lbl_1_bss_5393C];
        if (item == 0 || !fn_8005A5AC(item, lbl_1_bss_531D0)) {
            item = 0;
        }
        if (item != 0) {
            handler->dispatch(item);
            return;
        }
    }
    fn_1_1DA200();
    for (s32 i = lbl_1_bss_5361C; i < (self->list ? self->list->count : 0); i++) {
        Item* item = self->list->items[i];
        if (item == 0 || !fn_8005A5AC(item, lbl_1_bss_531D0)) {
            item = 0;
        }
        if (item != 0) {
            handler->dispatch(self->list->items[i]);
            lbl_1_bss_5393C = i;
        }
    }
}

void fn_1_1D72A4(Owner* self, Handler* handler) {
    if (lbl_1_bss_53940 < (self->list ? self->list->count : 0)) {
        Item* item = self->list->items[lbl_1_bss_53940];
        if (item == 0 || !fn_8005A5AC(item, lbl_1_bss_531CC)) {
            item = 0;
        }
        if (item != 0) {
            handler->dispatch(item);
            return;
        }
    }
    fn_1_1DA200();
    for (s32 i = lbl_1_bss_5361C; i < (self->list ? self->list->count : 0); i++) {
        Item* item = self->list->items[i];
        if (item == 0 || !fn_8005A5AC(item, lbl_1_bss_531CC)) {
            item = 0;
        }
        if (item != 0) {
            handler->dispatch(self->list->items[i]);
            lbl_1_bss_53940 = i;
        }
    }
}
}
