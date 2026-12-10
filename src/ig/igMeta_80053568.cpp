// Engine unit .text 0x80053568..0x80053694: resolves a field name to its
// element index in the current meta object's field list (fn_80053568).
#include "ig/ig_object.h"

extern "C" char* lbl_802329D4;
extern "C" char* lbl_801FC674;
extern "C" int strcmp(const char* a, const char* b);

// A nameable entry of the field list (the array at +0x10 of the list).
struct NamedEntry {
    void* vtable;   // +0x00
    igS32 unk04;    // +0x04
    char* name;     // +0x08
};

// Growable list of entries: count at +0x08, storage at +0x10.
struct EntryList : igObject {
    igS32 count;        // +0x08
    igS32 capacity;     // +0x0C
    NamedEntry** items; // +0x10
};

extern "C" void fn_80053568(void* self, const char* name) {
    if (!name) {
        *(igS32*)((char*)self + 0x44) = -1;
        return;
    }
    EntryList* list = *(EntryList**)(lbl_802329D4 + 0x28);
    if (list)
        list->addRef();
    igS32 n = list ? list->count : 0;
    for (igS32 i = 0; i < n; i++) {
        const char* s = list->items[i]->name;
        if (!s)
            s = lbl_801FC674;
        if (!strcmp(s, name)) {
            *(igS32*)((char*)self + 0x44) = i;
            if (list)
                list->release();
            return;
        }
    }
    if (list)
        list->release();
}
