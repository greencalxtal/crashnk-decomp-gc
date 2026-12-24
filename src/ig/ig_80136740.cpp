// ig unit .text 0x80136740-0x801367C4

#include "ig/ig_twins.h"

struct List {
    char _00[8];
    igS32 count;  // +0x08
    igS32 capacity;
    void** items; // +0x10
};
struct Owner {
    char _00[0x20];
    List* list;
};

extern "C" void fn_800288A4(void* list, igS32 index);

extern "C" void fn_80136740(Owner* owner, igS32 index) {
    List* list = owner->list;
    igObject* object = (igObject*)list->items[index];
    if (object)
        object->release();
    fn_800288A4(list, index);
    list->items[list->count] = 0;
}
