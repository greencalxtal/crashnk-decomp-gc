// fn_8013D820 updates every binding of a list; fn_8013D898/fn_8013D900 append a list to another.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

struct List {
    igU8 _00[8];
    igS32 count;  // 0x08
    igS32 cap;    // 0x0C
    void** items; // 0x10
};

struct Owner {
    igU8 _00[8];
    List* _08;
};

extern "C" {
igS32 fn_8013CDDC(void* self, igS32 unused, void* a, void* b);
void fn_8005B9F8(void* list, void* value);
void* fn_8013D0B0(void* p);
}

extern "C" igS32 fn_8013D820(Owner* self, igS32 unused, void* a, void* b) {
    igS32 n = self->_08->count;
    // retail passes whatever is in r4; fn_8013CDDC ignores it
    for (igS32 i = 0; i < n; i++)
        fn_8013CDDC(self->_08->items[i], 0, a, b);
    return 1;
}

#pragma dont_inline on
extern "C" igS32 fn_8013D898(Owner* self, List* src) {
    igS32 n = src->count;
    for (igS32 i = 0; i < n; i++)
        fn_8005B9F8(self->_08, src->items[i]);
    return 1;
}

#pragma dont_inline reset

extern "C" igS32 fn_8013D900(Owner* self, void* src) {
    fn_8013D898(self, (List*)fn_8013D0B0(src));
    return 1;
}
