// Engine unit .text 0x8002AFA4..0x8002B400: directory entry lookup, add and remove.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_directory.h"
#pragma auto_inline off

extern "C" {
void fn_800590E4(igObject* object);
void fn_800288A4(void* list, igS32 index);
void fn_8005B9F8(void* list, void* value);
void fn_8005A394(void* o, void* a, void* b);
igU8 fn_8002B200(Directory* self, igObject* obj);
bool fn_8002B278(igObject* obj, void* field, Directory* dir);
igS32 fn_8002B400(Directory* self, igObject* obj, char* name, igS32 flags);
}

extern "C" void fn_8002AFF0(DirRoot* self, igObject* obj);

extern "C" void fn_8002AFA4(DirRoot* self, char* name) {
    fn_8002AFF0(self, (igObject*)fn_8005BF04(self->_1C, lbl_802336C4, name));
}

static inline igS32 findEntry(DirObjectList* list, igObject* const& obj) {
    for (igS32 i = 0; i < list->_08; i++) {
        if (obj == list->_10[i])
            return i;
    }
    return -1;
}

extern "C" void fn_8002AFF0(DirRoot* self, igObject* obj) {
    igS32 index = findEntry((DirObjectList*)self->_1C, obj);
    if (index > -1) {
        DirObjectList* list = (DirObjectList*)self->_1C;
        if (list->_10[index])
            list->_10[index]->release();
        fn_800288A4(list, index);
        list->_10[list->_08] = 0;
    }
}

extern "C" void fn_8002B0BC(DirRoot* self, DirEntry* entry) {
    fn_8005B9F8(self->_1C, entry);
    entry->_0C = self;
}

extern "C" void* fn_8002B0FC(DirRoot* self, char* name) {
    return fn_8005BF04(self->_1C, lbl_802336C4, name);
}

extern "C" DirEntry* fn_8002B130(DirRoot* self, igS32 index) {
    if (index > -1 && index < self->_1C->_08)
        return self->_1C->_10[index];
    return 0;
}

extern "C" igU8 fn_8002B160(DirRoot* self, void* dir, void* obj) {
    for (igS32 i = 0; i < self->_1C->_08; i++) {
        DirEntry* e = self->_1C->_10[i];
        /* The +0x1C list holds another class: a byte flag at +0x10. */
        if (*(igU8*)((char*)e + 0x10) == 1) {
            if ((igU8)(igU32)((igObjectVt2*)e)->v0x050(dir, obj) == 1)
                return 1;
        }
    }
    return 0;
}

extern "C" igU8 fn_8002B200(Directory* self, igObject* obj) {
    igS32 index = fn_8005C0B0(self, lbl_80232B98, obj);
    if (index >= 0 && index < self->_08 && fn_8002AC84(self, index) == obj)
        return 1;
    return 0;
}

extern "C" bool fn_8002B278(igObject* obj, void* field, Directory* dir) {
    if (!obj)
        return 1;
    if (field)
        return (igS32)((igObjectVt*)field)->v0x0A0(obj) == -1;
    if (fn_8002B200(dir, obj) == 1)
        return 1;
    DirEntryList* list = ((DirRoot*)dir)->_18;
    igS32 n = list->_08;
    for (igS32 i = 0; i < n; i++) {
        if (fn_8002B160((DirRoot*)((DirRoot*)dir)->_18->_10[i], dir, obj) == 1)
            return 1;
    }
    fn_8002B400(dir, obj, 0, 0);
    return 0;
}

extern "C" igS32 fn_8002B370(Directory* self, igObject* obj, char* name) {
    if (obj) {
        fn_8005A394(obj, (void*)fn_8002B278, self);
        igS32 index = fn_8005C0B0(self, lbl_80232B98, obj);
        fn_80057B94(fn_8002ACB4(self, index), (igS32)name);
        return index;
    }
    return -1;
}
