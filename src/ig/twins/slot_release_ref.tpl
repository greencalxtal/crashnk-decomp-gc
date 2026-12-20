//@ reference: fn_800F7B0C
// Slot manager: release a reference from an entry. The entry's last value is
// popped through the +0x1C callback when it is the reference itself, the
// +0x18 cursor is reset when the count reaches it, and the entry is queued
// through ${s1}.
#include "main/twins.h"
#ifndef TWIN_SLOT_RELEASE_TYPES
#define TWIN_SLOT_RELEASE_TYPES
struct TwinSlotArray {
    char _00[8];
    s32 count;      // +0x08
    s32 capacity;   // +0x0C
    void** items;   // +0x10
};
struct TwinSlotEntry {
    char _00[8];
    s32 count;                      // +0x08
    s32 capacity;                   // +0x0C
    void** items;                   // +0x10
    void* _14;
    s32 cursor;                     // +0x18
    void (*callback)(void*, void*);  // +0x1C
};
struct TwinSlotRef {
    char _00[8];
    short id[2];    // +0x08/+0x0A
};
struct TwinSlotManager {
    char _00[0x10];
    TwinSlotArray* entries;  // +0x10
    char _14[0x1C];
    void* context;           // +0x30
    char _34[0x10];
    s32* offsets;            // +0x44
};
#endif
extern "C" void ${s1}(TwinSlotManager*, TwinSlotEntry*, s32);
extern "C" void ${name}(TwinSlotManager* manager, TwinSlotRef* ref) {
    s32 index = ref->id[1] + manager->offsets[ref->id[0]];
    TwinSlotEntry* entry = (TwinSlotEntry*)manager->entries->items[index];
    s32 lastIndex = entry->count - 1;
    void* last = entry->items[lastIndex];
    if (entry->callback && last == ref)
        entry->callback(last, manager->context);
    entry->count--;
    if (entry->count == entry->cursor)
        entry->cursor = -1;
    ${s1}(manager, entry, index);
}
