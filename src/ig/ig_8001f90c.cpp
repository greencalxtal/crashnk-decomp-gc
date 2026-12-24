// ig unit .text 0x8001F90C-0x8001F9FC
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_object.h"

extern "C" void fn_800282F4(void* array, igS32 count, igS32 elementSize);

struct List {
    igU8 _00[8];
    igS32 count;     // 8
    igS32 capacity;  // C
    igU32* data;     // 10
};

struct StringTable {
    igU8 _00[0x10];
    List* list;  // 10
};

static inline void setCount(List* list, igS32 n) {
    if (n >= 0) {
        if (n <= list->capacity)
            list->count = n;
        else
            fn_800282F4(list, n, 4);
    }
}

// Truncates the table after its n-th terminator. Retail quirk: the loop never
// advances the read pointer, so only data[0] is ever tested.
extern "C" void fn_8001F90C(igResult* out, StringTable* self, igS32 n) {
    igS32 found = 0;
    List* list = self->list;
    igU32* data = list->data;
    igS32 count = list->count;
    if (n == 0) {
        setCount(list, 0);
        *out = lbl_802339D8;
        return;
    }
    for (igS32 i = 0; i < count; i++) {
        if (*data == 0) {
            if (++found == n) {
                setCount(list, i + 1);
                *out = lbl_802339D8;
                return;
            }
        }
    }
    *out = lbl_802339DC;
}
