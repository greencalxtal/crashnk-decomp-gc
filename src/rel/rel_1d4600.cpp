// REL unit .text 0x1D4600..0x1D4668: boot helper that asks the boot manager
// (lbl_1_bss_730 + 0x54) for an object, forwards a word of lbl_1_bss_52990
// through its vtable slot +0x2C, then clears three words of that global.
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef void (*Vfn)(void*, void*);

extern "C" {
extern void* lbl_1_bss_730;
extern char lbl_1_bss_52990[];
extern void* fn_1_136A10(void*, int);
}

extern "C" void fn_1_1D4600(void) {
    void* object = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 1);
    (*(Vfn*)(*(char**)object + 0x2C))(object, *(void**)(lbl_1_bss_52990 + 0x14));
    *(void**)(lbl_1_bss_52990 + 0x14) = 0;
    *(void**)(lbl_1_bss_52990 + 0x18) = 0;
    *(void**)(lbl_1_bss_52990 + 0x1C) = 0;
}
