// Engine unit .text 0x8005BC74..0x8005BFD8: object-list remove/find helpers
// (4 functions). The list layout is count at +8, capacity at +0xC, element
// array at +0x10 (as in igContainer, plus the array pointer).
#include "ig/ig_object.h"

extern "C" {
void fn_800288A4(void* self, igS32 index);
void fn_8005B9F8(void* self, igObject* value);
void fn_8004612C(char** out, void* field, igObject* object);
void fn_8006BD54(void* block, void* chunk);
int strcmp(const char*, const char*);
}

struct igObjectArray : igContainer {
    igObject** _data; // +0x10
};

struct igField {
    igU8  _00[8];
    igS32 _offset; // +8
};

static inline igS32 indexOf(igObjectArray* self, igObject* value, igS32 start) {
    igS32 count = self->_08;
    igS32 i;
    for (i = start; i < count; i++)
        if (value == (igObject*)self->_data[i])
            return i;
    return -1;
}

extern "C" igResult fn_8005BC74(igObjectArray* self, igObject* value, igS32 start) {
    igS32 index = indexOf(self, value, start);
    if (index >= 0) {
        igObject* old = self->_data[index];
        if (old)
            old->release();
        fn_800288A4(self, index);
        self->_data[self->_08] = 0;
        return lbl_802339D8;
    }
    return lbl_802339DC;
}

extern "C" igS32 fn_8005BD60(igObjectArray* self, igObject* value, igS32 start) {
    igS32 removed = 0;
    igS32 index = indexOf(self, value, start);
    while (index >= 0) {
        igObject* old = self->_data[index];
        if (old)
            old->release();
        fn_800288A4(self, index);
        self->_data[self->_08] = 0;
        removed++;
        index = indexOf(self, value, index);
    }
    return removed;
}

extern "C" igS32 fn_8005BE88(igObjectArray* self, igObject* value) {
    igS32 index = indexOf(self, value, 0);
    if (index == -1) {
        index = self->_08;
        fn_8005B9F8(self, value);
    }
    return index;
}

extern "C" igObject* fn_8005BF04(igObjectArray* self, void* field, const char* name) {
    if (!field || !name)
        return 0;
    igS32 count = self->_08;
    for (igS32 i = 0; i < count; i++) {
        igObject* elem = self->_data[i];
        char* ref;
        fn_8004612C(&ref, field, elem);
        char* p = ref;
        if (p) {
            igStringHeader* h = (igStringHeader*)(p - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        if (p && strcmp(p, name) == 0)
            return elem;
    }
    return 0;
}
