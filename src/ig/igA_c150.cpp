// Engine unit .text 0x8005C150..0x8005C2D4: object-list sort by a field
// (1 function). Bubble sort over the ref-counted element array; the setter
// re-references a slot (addRef new, release old, bounds-checked store).
#include "ig/ig_object.h"

struct igObjectArray : igContainer {
    igObject** _data; // +0x10
};

struct igField {
    igU8  _00[8];
    igS32 _offset; // +8
};

static inline void setRef(igObjectArray* self, igS32 index, igObject* value) {
    if (value)
        value->addRef();
    igObject* old = self->_data[index];
    if (old)
        old->release();
    if (self->_08 && index >= 0 && index < self->_08)
        self->_data[index] = value;
}

extern "C" void fn_8005C150(igObjectArray* self, igField* field) {
    if (!field)
        return;
    igS32 count = self->_08;
    if (count < 2)
        return;
    igS32 swapped;
    do {
        swapped = 0;
        void* prev = *(void**)((char*)self->_data[0] + field->_offset);
        for (igS32 i = 1; i < count; i++) {
            igObject* elem = self->_data[i];
            void* v = *(void**)((char*)elem + field->_offset);
            if (prev > v) {
                setRef(self, i, self->_data[i - 1]);
                setRef(self, i - 1, elem);
                swapped = 1;
            }
            prev = v;
        }
    } while (swapped);
}
