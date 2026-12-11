// REL unit .text 0x104860..0x104958 (inside auto/tu_103b9c): closes the
// +0x2D8 handle of the manager: resets the frame handle (two calls) and
// releases it when the owner is flagged, or pushes a value into the ring
// buffer otherwise; also closes the +0x2FB registration.

extern "C" {
extern int lbl_1_data_15AF8;
extern void* lbl_1_bss_48BE0;
void fn_1_214288(void*);
void fn_1_214160(void*);
void fn_1_13B864(void*);
void fn_800590E4(void*);

void fn_1_104860(char* self) {
    if (*(void**)(self + 0x2D8) == 0)
        return;
    if (*(unsigned*)(*(char**)(self + 0x294) + 8) & 2) {
        char* r = *(char**)(*(char**)(*(char**)(self + 0x294) + 0x1C) + 0x10);
        r = *(char**)r;
        fn_1_214288(r);
        fn_1_214160(r);
        char* o = *(char**)(self + 0x2D8);
        if (o != 0) {
            int c = *(int*)(o + 4) - 1;
            *(int*)(o + 4) = c;
            if ((c & 0x7FFFFF) == 0)
                fn_800590E4(o);
        }
        *(void**)(self + 0x2D8) = 0;
        if (*(unsigned char*)(self + 0x2FB) != 0) {
            fn_1_13B864(lbl_1_bss_48BE0);
            *(unsigned char*)(self + 0x2FB) = 0;
        }
    } else {
        char* q = *(char**)(self + 0x2A8);
        *(int*)(*(char**)(q + 4) + *(int*)(q + 0x10) * 4) = lbl_1_data_15AF8;
        *(int*)(q + 0x10) = (*(int*)(q + 0x10) + 1) % *(int*)(q + 8);
    }
}
}
