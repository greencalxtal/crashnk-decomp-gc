// Engine unit .text 0x800633C4..0x800636A8: finds (or creates) the meta-field
// handle for a class by id and name (1 function). The list holds ref-counted
// field objects; a field has its id at +8 and a name string behind the
// object at +0x10 (+8).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FC674; // empty name fallback
void fn_8005BAB8(void* list, igS32 newCount);
void* fn_8005A8B4(void* self);
void* fn_800638F0(void* name);
void fn_8006A5D0(void* handle, const char* name);
igS32 fn_8006AE68(const char* a, const char* b);
int strcmp(const char*, const char*);
}

struct FieldEntry : igObject {
    igS32  _08;   // id
    void*  _0C;
    void*  _10;   // descriptor whose +8 is the name string
};

struct FieldList : igContainer {
    FieldEntry** _data; // +0x10
};

struct FieldContext : igObject {
    FieldList* _08;
    igU8       _0C[0x15 - 0x0C];
    igU8       _15;
};

extern "C" FieldEntry* fn_800633C4(FieldContext* self, igS32 id, const char* name, igU8 create) {
    FieldList* list = self->_08;
    FieldEntry* found = 0;
    igS32 freeIndex = -1;
    for (igS32 i = 0; i < list->_08; i++) {
        FieldEntry* entry = list->_data[i];
        if (entry)
            entry->addRef();
        if (found)
            found->release();
        found = entry;
        if (entry && entry->_08 == id) {
            char* entryName = *(char**)((char*)entry->_10 + 8);
            if (!entryName)
                entryName = (char*)lbl_801FC674;
            igS32 differs = self->_15 ? strcmp(entryName, name) != 0
                                      : fn_8006AE68(entryName, name) != 0;
            if (!differs) {
                if (found)
                    found->release();
                return found;
            }
        }
        if (!entry && freeIndex < 0)
            freeIndex = i;
    }
    if (create) {
        if (freeIndex < 0) {
            igS32 oldCount = list->_08;
            fn_8005BAB8(list, oldCount * 2);
            freeIndex = oldCount; // the first new slot
        }
        void* created = fn_8005A8B4(self);
        if (found)
            found->release();
        FieldEntry* entry = (FieldEntry*)fn_800638F0(created);
        found = entry;
        if (entry)
            entry->addRef();
        list = self->_08;
        FieldEntry* old = list->_data[freeIndex];
        if (old)
            old->release();
        if (list->_08 && freeIndex >= 0 && freeIndex < list->_08)
            list->_data[freeIndex] = entry;
        found->_08 = id;
        fn_8006A5D0(found->_10, name);
        if (found)
            found->release();
        return found;
    }
    if (found)
        found->release();
    return 0;
}
