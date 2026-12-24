// ig unit .text 0x801361E0-0x801362B0

#include "ig/ig_twins.h"

struct List {
    char _00[8];
    igS32 count;    // +0x08
    igS32 capacity; // +0x0C
    void** items;   // +0x10
};
struct Keyed {
    char _00[8];
    igS32 index;    // +0x08: slot in the list, -1 until assigned
};

extern "C" igMetaObject* lbl_80240A60;
extern "C" bool fn_8005695C(void* self, igMetaObject* meta);
extern "C" void fn_800282F4(void* vec, igS32 n, igS32 elem);

extern "C" void fn_801361E0(List* list, Keyed* object, void* value) {
    if (fn_8005695C(object, lbl_80240A60)) {
        igS32 index = object->index;
        if (index < 0)
            index = object->index = list->count;
        if (index >= list->count && index + 1 >= 0) {
            if (index + 1 <= list->capacity)
                list->count = index + 1;
            else
                fn_800282F4(list, index + 1, 4);
        }
        igS32 count = list->count;
        if (count != 0 && index >= 0 && index < count)
            list->items[index] = value;
    }
}
