// REL unit .text 0x167960..0x167A78: two card-object helpers (fn_1_167960,
// fn_1_1679EC). Each asks the virtual at +0xB8 whether a card op is busy; when
// idle and the flag at +0x68 is clear it runs the virtuals +0x78 and +0xD0(0x13)
// and returns 0, otherwise it copies the counter at +0x64 into +0xC8 (or +0xCC)
// and returns 1. Equivalent: vtable calls go through the retail slot offsets,
// the vtable is not declared as a class.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

static void* card_vslot(char* self, int off) {
    return *(void**)(*(char**)(self + 4) + off);
}

static void card_vcall(char* self, int off) {
    ((void (*)(void*))card_vslot(self, off))(self);
}

static void card_vcall1(char* self, int off, int a) {
    ((void (*)(void*, int))card_vslot(self, off))(self, a);
}

static int card_vint(char* self, int off) {
    return ((int (*)(void*))card_vslot(self, off))(self);
}

extern "C" int fn_1_167960(char* self) {
    if ((unsigned char)card_vint(self, 0xB8) == 0 && *(unsigned char*)(self + 0x68) == 0) {
        card_vcall(self, 0x78);
        card_vcall1(self, 0xD0, 0x13);
        return 0;
    }
    *(int*)(self + 0xC8) = *(int*)(self + 0x64);
    return 1;
}

extern "C" int fn_1_1679EC(char* self) {
    if ((unsigned char)card_vint(self, 0xB8) == 0 && *(unsigned char*)(self + 0x68) == 0) {
        card_vcall(self, 0x78);
        card_vcall1(self, 0xD0, 0x13);
        return 0;
    }
    *(int*)(self + 0xCC) = *(int*)(self + 0x64);
    return 1;
}
