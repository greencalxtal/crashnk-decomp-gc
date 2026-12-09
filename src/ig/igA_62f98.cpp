// Engine unit .text 0x80062F98..0x80063050: clears an object list and its
// owner's sub-list (1 function).
#include "ig/ig_object.h"

extern "C" void fn_8005B960(void* list);

struct igObjectArray : igContainer {
    igObject** _data; // +0x10
};

extern "C" void fn_80062F98(void* self) {
    igObjectArray* list = *(igObjectArray**)((char*)self + 0x10);
    igS32 count = list->_08;
    for (igS32 i = 0; i < count; i++) {
        igObject* obj = list->_data[i];
        if (obj)
            obj->release();
    }
    igS32 remaining = list->_08;
    for (igS32 i = 0; i < remaining; i++)
        list->_data[i] = 0;
    list->_08 = 0;
    fn_8005B960(*(void**)((char*)self + 8));
}
