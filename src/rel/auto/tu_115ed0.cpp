// REL unit .text 0x115ED0..0x116300 (auto/tu_115ed0): destructor body of the
// post-race screen object. Releases every owned sub-object slot (each release
// is the two-step virtual sequence below) and clears the slot.
// Equivalent: slot order is retail order, the loops are not unrolled.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

// Retail sequence for one owned object p: slot 2 of the table at p+4 is called
// as (p, -1); then slot 0x2C of the vtable of *p is called as (*p, p).
static void release_child(char* p) {
    void** tbl = *(void***)(p + 4);
    ((void (*)(char*, int))tbl[2])(p, -1);
    char* q = *(char**)p;
    char* vt = *(char**)q;
    ((void (*)(char*, char*))*(void**)(vt + 0x2C))(q, p);
}

static void release_slot(char* slot) {
    char* p = *(char**)slot;
    if (p != 0) {
        release_child(p);
        *(char**)slot = 0;
    }
}

extern "C" void fn_1_115ED0(char* self) {
    for (s32 i = 0; i < 4; i++) {
        char* b = self + i * 0x54;
        release_slot(b + 0x1C);
        release_slot(b + 0x20);
        release_slot(b + 0x24);
        release_slot(b + 0x28);
        release_slot(b + 0x30);
        for (s32 j = 0; j < 8; j++) {
            release_slot(b + 0x38 + j * 4);
        }
        for (s32 j = 0; j < 4; j++) {
            release_slot(b + 0x60 + j * 4);
        }
        release_slot(b + 0x34);
        release_slot(b + 0x5C);
    }
    for (s32 j = 0; j < 8; j++) {
        release_slot(self + 0x16C + j * 4);
    }
    for (s32 j = 0; j < 6; j++) {
        release_slot(self + 0x198 + j * 4);
    }
    release_slot(self + 0x1F0);
    release_slot(self + 0x1F4);
}
