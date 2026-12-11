// Engine unit .text 0x800B0158..0x800B06C4: grows the engine callback tables
// to the current object count and fills the new slots (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;
typedef igU32 u32;
typedef igU8 u8;

extern "C" {
extern char lbl_80239C18[];
extern void* lbl_80239D50;

u8 fn_8005695C(void* a, void* b);
s32 fn_80056984(void* container);
void* fn_800569A8(void* container, s32 index);
void fn_800282F4(void* container, s32 count, s32 size);

void fn_800B06C4();
void fn_800B06CC();
void fn_800B06D0();
void fn_800B06D8();
void fn_800B06DC();
void fn_800B06E4();
void fn_800B06E8();
void fn_800B06EC();
void fn_800B06F4();
void fn_800B06F8();
void fn_800B0700();
void fn_800B0704();
}

// A growable table: element count at +8, capacity at +0xC, data at +0x10.
struct Table {
    char _00[8];
    s32 count;
    s32 capacity;
    void** data;
};

static Table* tableAt(s32 offset) {
    return *(Table**)(lbl_80239C18 + offset);
}

// Sizes a table for n entries (retail grows through fn_800282F4).
static void resizeTable(Table* t, s32 n) {
    if (n < 0) return;
    if (n <= t->capacity)
        t->count = n;
    else
        fn_800282F4(t, n, 4);
}

// Registers one callback at `index` when the table holds it.
static void fillEntry(Table* t, s32 index, void* callback) {
    if (t->count != 0 && index >= 0 && index < t->count) t->data[index] = callback;
}

// Fills the entries [start, end) of a table with a callback.
static void fillRange(Table* t, s32 start, s32 end, void* callback) {
    for (s32 i = start; i < end; i++) fillEntry(t, i, callback);
}

extern "C" void fn_800B0158(void* arg0) {
    void* manager = lbl_80239D50;
    if (fn_8005695C(arg0, manager) == 0 || manager == arg0) return;
    s32 n = fn_80056984(manager);
    s32 old = tableAt(0x120)->count;
    if (n <= old) return;
    ((Table*)fn_800569A8(manager, old))->count = old;

    resizeTable(tableAt(0x108), n);
    fillEntry(tableAt(0x108), old, (void*)&fn_800B0704);
    resizeTable(tableAt(0x10C), n);
    fillEntry(tableAt(0x10C), old, (void*)&fn_800B0700);
    resizeTable(tableAt(0x110), n);
    fillEntry(tableAt(0x110), old, (void*)&fn_800B06F8);
    resizeTable(tableAt(0x114), n);
    fillEntry(tableAt(0x114), old, (void*)&fn_800B06F4);
    resizeTable(tableAt(0x118), n);
    fillEntry(tableAt(0x118), old, (void*)&fn_800B06EC);
    resizeTable(tableAt(0x11C), n);
    fillEntry(tableAt(0x11C), old, (void*)&fn_800B06E8);
    resizeTable(tableAt(0x120), n);
    fillEntry(tableAt(0x120), old, (void*)&fn_800B06E4);
    resizeTable(tableAt(0x124), n);
    fillEntry(tableAt(0x124), old, (void*)&fn_800B06DC);
    resizeTable(tableAt(0x128), n);
    fillEntry(tableAt(0x128), old, (void*)&fn_800B06D8);

    s32 n2 = n * n;
    s32 old2 = old * old;
    resizeTable(tableAt(0xFC), n2);
    fillRange(tableAt(0xFC), old2, n2, (void*)&fn_800B06D0);
    resizeTable(tableAt(0x100), n2);
    fillRange(tableAt(0x100), old2, n2, (void*)&fn_800B06CC);
    resizeTable(tableAt(0x104), n2);
    fillRange(tableAt(0x104), old2, n2, (void*)&fn_800B06C4);
}
