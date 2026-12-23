// REL unit .text 0x1C886C..0x1C898C: registration sweep over the two global
// entry lists (fn_1_1C886C, 288 B). Carved from auto/tu_1c886c.cpp.
//
// Each list has a 0x20-byte entry stride, the array at +4 and the count at
// +0x10. Every entry is handed to the registrar fn_1_901C together with the
// two callbacks and the +0x58 field of the global owner object. The second
// list is only swept when the state object at lbl_1_bss_28B0 has both +0x180
// and +0x184 clear.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

extern "C" {
extern void* lbl_1_bss_28B0;   // state object (pointer variable)
extern void* lbl_1_bss_4F7B0;  // first entry list (pointer variable)
extern void* lbl_1_bss_4F7B4;  // second entry list (pointer variable)
extern void* lbl_1_bss_730;    // global owner object (pointer variable)
void fn_1_1C9874();            // first callback
void fn_1_1C99F4();            // second callback
void fn_1_901C(void* item, void (*a)(), void (*b)(), void* c, void* d);
}

// Registers every entry of one list. The count and the owner's +0x58 word are
// re-read on each pass, as the retail loop does.
static void registerList(void* list) {
    for (s32 i = 0; i < *(s32*)((char*)list + 0x10); i++) {
        void* c = *(void**)((char*)lbl_1_bss_730 + 0x58);
        fn_1_901C(*(char**)((char*)list + 4) + i * 0x20, fn_1_1C9874, fn_1_1C99F4, c, c);
    }
}

extern "C" void fn_1_1C886C() {
    if (lbl_1_bss_4F7B0 != 0)
        registerList(lbl_1_bss_4F7B0);
    if (*(s32*)((char*)lbl_1_bss_28B0 + 0x180) == 0 && *(s32*)((char*)lbl_1_bss_28B0 + 0x184) == 0) {
        if (lbl_1_bss_4F7B4 != 0)
            registerList(lbl_1_bss_4F7B4);
    }
}
