// REL unit .text 0x116398..0x11682C (auto/tu_116398): destructor body of the
// sub-object block (fn_1_116398) and its constructor (fn_1_116774: four
// fn_80007024 array constructions). Equivalent: slot order is retail order.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

extern "C" {
void fn_1_114980();
void fn_1_FCEFC();
void fn_1_11682C();
void fn_80007024(void* dst, void (*ctor)(), int a, int b, int c);
}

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

extern "C" void fn_1_116398(char* self) {
    for (s32 i = 0; i < 4; i++) {
        char* b = self + i * 0x20;
        release_slot(b + 0x10);
        release_slot(b + 0x14);
        release_slot(b + 0x18);
        release_slot(b + 0x1C);
        release_slot(b + 0x24);
    }
    for (s32 j = 0; j < 8; j++) {
        release_slot(self + 0x98 + j * 4);
    }
    release_slot(self + 0xC4);
    release_slot(self + 0xC8);
    release_slot(self + 0xD0);
    release_slot(self + 0xD4);
    release_slot(self + 0xC);
    release_slot(self + 0xD8);
    release_slot(self + 0xE0);
}

extern "C" char* fn_1_116774(char* self) {
    fn_80007024(self + 0x54, fn_1_114980, 0, 8, 4);
    fn_80007024(self + 0xA0, fn_1_114980, 0, 8, 4);
    fn_80007024(self + 0x4C0, fn_1_FCEFC, 0, 0xC, 3);
    fn_80007024(self + 0x4E4, fn_1_11682C, 0, 0x14, 3);
    fn_80007024(self + 0x520, fn_1_FCEFC, 0, 0xC, 3);
    return self;
}
