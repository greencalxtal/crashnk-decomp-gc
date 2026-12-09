// Engine unit .text 0x8005BFD8..0x8005C150: object-list field lookups
// (3 functions). The list layout is count at +8, capacity at +0xC, element
// array at +0x10; a meta field stores its byte offset at +8.
#include "ig/ig_object.h"

struct igObjectArray : igContainer {
    igObject** _data; // +0x10
};

struct igField {
    igU8  _00[8];
    igS32 _offset; // +8
};

extern "C" igObject* fn_8005BFD8(igObjectArray* self, igField* field, void* value) {
    igS32 count = self->_08;
    if (!field)
        return 0;
    for (igS32 i = 0; i < count; i++) {
        igObject* obj = self->_data[i];
        if (obj) {
            if (*(void**)((char*)obj + field->_offset) == value)
                return obj;
        }
    }
    return 0;
}

extern "C" igS32 fn_8005C0B0(igObjectArray* self, igField* field, void* value);

extern "C" igObject* fn_8005C034(igObjectArray* self, igField* field, void* value) {
    if (!field)
        return 0;
    igS32 index = fn_8005C0B0(self, field, value);
    if (index >= self->_08)
        return 0;
    igObject* obj = self->_data[index];
    if (*(void**)((char*)obj + field->_offset) != value)
        return 0;
    return obj;
}

extern "C" igS32 fn_8005C0B0(igObjectArray* self, igField* field, void* value) {
    if (!field)
        return -1;
    igS32 count = self->_08;
    if (count < 1)
        return 0;
    igS32 lo = 0;
    igS32 hi = count - 1;
    while (lo < hi) {
        igS32 mid = (lo + hi) >> 1;
        igObject* obj = self->_data[mid];
        void* v = *(void**)((char*)obj + field->_offset);
        if (v < value)
            lo = mid + 1;
        else if (v > value)
            hi = mid - 1;
        else
            return mid;
    }
    igObject* obj = self->_data[lo];
    igS32 pos = lo;
    if (*(void**)((char*)obj + field->_offset) < value)
        pos = lo + 1;
    return pos;
}
