// Engine unit .text 0x80114EC4..0x80114ED8: item `i` of the list at +0x74.

#include "ig/ig_types.h"

struct List {
    igU8 _00[0x10];
    void** data;
};

struct Self {
    igU8 _00[0x74];
    List* list;
};

extern "C" void* fn_80114EC4(Self* self, igS32 i) {
    return self->list->data[i];
}
