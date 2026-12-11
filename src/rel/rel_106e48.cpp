// REL unit .text 0x106EE4..0x106F9C (tu_106e48).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): release helpers.
// Both functions walk a 12-entry pointer array at +4 of the object and
// release each non-null entry through a dedicated helper.

typedef unsigned int u32;

extern "C" void fn_1_108620(void*);
extern "C" void fn_1_108680(void*);

struct Obj_106e48 {
    u32 unk0;
    void* entries[12];
};

extern "C" void fn_1_106EE4(Obj_106e48* self) {
    for (int i = 0; i < 12; i++) {
        if (self->entries[i] != 0) {
            fn_1_108620(self->entries[i]);
        }
    }
}

extern "C" void fn_1_106F40(Obj_106e48* self) {
    for (int i = 0; i < 12; i++) {
        if (self->entries[i] != 0) {
            fn_1_108680(self->entries[i]);
        }
    }
}
