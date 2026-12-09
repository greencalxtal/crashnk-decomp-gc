// Engine unit .text 0x80061F38..0x80062054: list scans (2 functions). The
// first counts entries with a given id, the second finds the n-th one and
// hands its referenced object back through a ref-counted out slot.
#include "ig/ig_object.h"

struct EntryList : igContainer {
    void** _data; // +0x10
};

extern "C" igS32 fn_80061F38(void* self, igS32 id) {
    EntryList* list = *(EntryList**)((char*)self + 8);
    igS32 count = 0;
    for (igS32 i = 0; i < list->_08; i++) {
        void* obj = list->_data[i];
        if (obj && *(igS32*)((char*)obj + 8) == id)
            count++;
    }
    return count;
}

extern "C" igS32 fn_80061F84(void* self, igS32 id, igU32 ordinal, igObject** out) {
    EntryList* list = *(EntryList**)((char*)self + 8);
    igU32 seen = 0;
    for (igS32 i = 0; i < list->_08; i++) {
        void* obj = list->_data[i];
        if (obj && *(igS32*)((char*)obj + 8) == id) {
            if (seen == ordinal) {
                igObject* value = *(igObject**)((char*)obj + 0x10);
                if (value)
                    value->addRef();
                igObject* old = *out;
                if (old)
                    old->release();
                *out = value;
                return 1;
            }
            seen++;
        }
    }
    return 0;
}
