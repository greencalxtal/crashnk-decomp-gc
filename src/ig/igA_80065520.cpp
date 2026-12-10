// Engine unit .text 0x80065520..0x80065890: a registry of refcounted entries
// backed by a growable container (3 functions). fn_80065520 removes one entry
// by name once its +0x30 count drops below 1; fn_800656E8 clears the whole
// registry; fn_800657C8 drops every entry the predicate accepts.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233274;
void fn_800648F4(igObject** out, void* self, char* name);
void fn_800288A4(void* vec, igU32 index);
igU8 fn_8005A5AC(void* obj, void* key);
}

struct Entry : igObject {
    igU8 _08[0x30 - 0x08];
    igS32 f30;  // 0x30
};

struct Container : igObject {
    igS32 count;   // 8
    igS32 cap;     // C
    Entry** data;  // 0x10
};

struct Registry : igObject {
    Entry* cur;       // 8
    Container* list;  // C
};

extern "C" void fn_80065520(Registry* self, char* name) {
    igObject* found = 0;
    fn_800648F4(&found, self, name);
    igObject* obj = found;
    if (obj)
        obj->addRef();
    if (found)
        found->release();
    if (obj == 0)
        return;
    if (--((Entry*)obj)->f30 < 1) {
        Container* list = self->list;
        igS32 idx = -1;
        for (igS32 i = 0; i < list->count; i++) {
            if (list->data[i] == (Entry*)obj) {
                idx = i;
                break;
            }
        }
        Container* c = self->list;
        if (c->data[idx])
            c->data[idx]->release();
        fn_800288A4(c, idx);
        c->data[c->count] = 0;
        if (self->cur == (Entry*)obj) {
            if (obj)
                obj->release();
            self->cur = 0;
        }
    }
    if (obj)
        obj->release();
}

extern "C" void fn_800656E8(Registry* self) {
    Container* c = self->list;
    for (igS32 i = 0; i < c->count; i++) {
        if (c->data[i])
            c->data[i]->release();
    }
    for (igS32 i = 0; i < c->count; i++)
        c->data[i] = 0;
    c->count = 0;
    if (self->cur)
        self->cur->release();
    self->cur = 0;
}

extern "C" void fn_800657C8(Registry* self) {
    Container* c = self->list;
    for (igS32 i = c->count - 1; i >= 0; i--) {
        if (fn_8005A5AC(c->data[i], lbl_80233274)) {
            if (c->data[i])
                c->data[i]->release();
            fn_800288A4(c, i);
            c->data[c->count] = 0;
        }
    }
}
