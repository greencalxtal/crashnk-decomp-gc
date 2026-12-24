// ig unit .text 0x8012659C-0x801267DC (4 functions): registers and removes a named object
// in the "system" registry, and two lookups in the list at +0x14 of its class.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802329D4;
extern void* lbl_802336C4;
extern const char lbl_801E6674[]; /* "system" */
extern const char lbl_8021B490[];
extern const char lbl_8021B498[];

void fn_801263EC();
void* fn_8004E1C0();
igObject* fn_801267EC(void* pool);
void fn_80057B94(void* obj, const char* name);
void fn_800648F4(igObject** out, void* self, const char* name);
void fn_8002B0BC(void* self, void* obj);
void fn_8002AFA4(void* self, const char* name);
void fn_80038B0C(void* target, void* self, igS32 value, void* key);
void* fn_8005BF04(void* table, void* key, const char* name);
}

struct Entry : igObject {
    igS32 _08;
    igU8 _0C[0x14 - 0x0C];
    igS32 state;  // +0x14
};

struct EntryList : igObject {
    igS32 count;  // +0x08
    igS32 _0C;
    Entry** data;  // +0x10

    /* The engine's list searches any 4-byte element as a raw word. */
    igS32 find4(const igU32* key) const {
        for (igS32 i = 0; i < count; i++)
            if (*key == ((const igU32*)data)[i])
                return i;
        return -1;
    }
    igS32 indexOf(Entry* const& e) const { return find4((const igU32*)&e); }
};

struct Holder : igObject {
    igU8 _08[0x14 - 0x08];
    EntryList* entries;  // +0x14
};

/* Release that reads the pointer again after the decrement, as retail does. */
static inline void releaseSlot(igObject*& slot) {
    if (slot) {
        slot->_refCount--;
        if ((slot->_refCount & 0x7FFFFF) == 0)
            fn_800590E4(slot);
    }
}

extern "C" void fn_8012659C() {
    fn_801263EC();
    igObject* obj = fn_801267EC(fn_8004E1C0());
    igObject* const& held = obj;
    fn_80057B94(held, lbl_8021B498);
    igObject* system;
    fn_800648F4(&system, lbl_802329D4, lbl_801E6674);
    fn_8002B0BC(system, held);
    releaseSlot(system);
    if (held)
        held->release();
}

extern "C" void fn_80126650() {
    igObject* system;
    fn_800648F4(&system, lbl_802329D4, lbl_801E6674);
    fn_8002AFA4(system, lbl_8021B498);
    releaseSlot(system);
}

extern "C" igS32 fn_801266C4(Holder* self, void* target, Entry* entry) {
    Entry* key = entry;
    igS32 i = self->entries->indexOf(key);
    if (i == -1)
        return 0;
    Entry* e = self->entries->data[i];
    if (e->state == 2)
        return 0;
    fn_80038B0C(target, self, e->_08, entry);
    return 1;
}

extern "C" void* fn_80126774(Holder* self, const char* name) {
    void* found = fn_8005BF04(self->entries, lbl_802336C4, name);
    if (found)
        return found;
    return fn_8005BF04(self->entries, lbl_802336C4, lbl_8021B490);
}
