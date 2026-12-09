// Engine unit .text 0x80061C88..0x80061E00: propagates a class's field values
// to the matching entries (1 function).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FC674;
igS32 fn_80061E00(void* self, const char* name, igU8 create);
void* fn_800636A8(void* self, igS32 index);
void* fn_800633C4(void* self, igS32 id, const char* name, igU8 create);
void fn_80062EF4(void* self, igS32 id, const char* name, void* value);
void fn_800590E4(void* object);
}

struct Entry : igObject {
    igS32 _08;
    void* _0C;
    void* _10;
};

struct EntryList : igContainer {
    Entry** _data; // +0x10
};

extern "C" igS32 fn_80061C88(void* self, void* owner, igU8 force) {
    EntryList* list = *(EntryList**)((char*)owner + 8);
    Entry* current = 0;
    for (igS32 i = 0; i < list->_08; i++) {
        Entry* entry = list->_data[i];
        if (entry)
            entry->addRef();
        if (current)
            current->release();
        current = entry;
        if (entry) {
            igS32 id = fn_80061E00(self, (const char*)fn_800636A8(owner, entry->_08), 1);
            if (force == 0) {
                char* name = *(char**)((char*)entry->_10 + 8);
                if (!name)
                    name = (char*)lbl_801FC674;
                if (fn_800633C4(self, id, name, 0) != 0)
                    continue;
            }
            char* name2 = *(char**)((char*)entry->_10 + 8);
            if (!name2)
                name2 = (char*)lbl_801FC674;
            char* value = *(char**)((char*)entry->_0C + 8);
            if (!value)
                value = (char*)lbl_801FC674;
            fn_80062EF4(self, id, name2, value);
        }
    }
    if (current)
        current->release();
    return 1;
}
