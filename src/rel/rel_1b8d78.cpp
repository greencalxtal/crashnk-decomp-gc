// REL unit .text 0x1B8D78..0x1B8DCC (inside auto/tu_1b8d78): fetches the boot
// manager at lbl_1_bss_730+0x54 and forwards self to its virtual slot 0x1C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

extern "C" {
extern char* lbl_1_bss_730;

char* fn_1_136A10(char* arg, int mode);

void* fn_1_1B8D78(char* self);
}

typedef void* (*MethodFn)(char*, char*);

void* fn_1_1B8D78(char* self) {
    char* manager = fn_1_136A10(*(char**)(lbl_1_bss_730 + 0x54), 0);
    return (*(MethodFn*)((char*)*(void**)manager + 0x1C))(manager, self);
}
