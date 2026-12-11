// REL unit .text 0x108620..0x1086D0 (inside auto/tu_108620): two flag-guarded
// calls on the object at +4, with the low flag bit at +8.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned int u32;

extern "C" {
void fn_1_213E08(void*);
void fn_1_213D9C(void*);
}

// if the object is set, the flag is clear and its word 0x18 has bit 3, call
// fn_1_213E08 and set the flag.
extern "C" void fn_1_108620(u32* self) {
    u32* object = (u32*)self[1];
    if (object != 0 && (self[2] & 1) == 0 && (object[0x18 / 4] & 8) != 0) {
        fn_1_213E08(object);
        self[2] = (self[2] & ~1u) | 1;
    }
}

// if the object is set and the flag is set, call fn_1_213D9C and clear it.
extern "C" void fn_1_108680(u32* self) {
    u32* object = (u32*)self[1];
    if (object != 0 && (self[2] & 1) != 0) {
        fn_1_213D9C(object);
        self[2] &= ~1u;
    }
}
