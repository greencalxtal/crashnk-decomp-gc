// ig unit .text 0x800E1F24-0x800E1F50: light entry vec3 getter (+0x3C), see
// igA_800E1F50.cpp for the entry layout.
#include "ig/ig_types.h"

struct Vec3 {
    igF32 x, y, z;
    void set(igF32 a, igF32 b, igF32 c) { x = a; y = b; z = c; }
};

struct LightEntry {
    igU8 _00[0x3C];
    Vec3 dirB;  // 0x3C
    igU8 _48[0xA8 - 0x48];
};
struct EntryList {
    igU8 _00[0xC];
    LightEntry* entries;  // 0xC
};
struct State {
    igU8 _000[0x4E8];
    EntryList* entryList;  // 0x4E8
};

extern "C" void fn_800E1F24(State* self, igS32 index, Vec3* out) {
    LightEntry* entry = &self->entryList->entries[index];
    out->set(entry->dirB.x, entry->dirB.y, entry->dirB.z);
}
