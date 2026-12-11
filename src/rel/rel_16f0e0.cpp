// REL unit .text 0x16F0E0..0x16F22C (inside auto/tu_16ed98): deleting
// destructor of a manager: releases the +0xC handle, the 0xC-stride array at
// +4 (each element and its +0x10 handle), the +0 object, detaches from
// lbl_1_bss_49064 and deletes self when flag > 0.

extern "C" {
extern void* lbl_1_bss_49064;
void fn_80006E00(void*);

char* fn_1_16F0E0(char* self, short flag) {
    if (self == 0)
        return self;
    char* p = *(char**)(self + 0xC);
    if (p != 0)
        (*(void (**)(void*, char*))(*(char**)*(void**)p + 0x2C))((char*)*(void**)p, (char*)*(void**)(p + 4));
    (*(void (**)(void*, char*))(*(char**)*(void**)p + 0x2C))((char*)*(void**)p, p);
    for (unsigned i = 0; i < *(unsigned*)(self + 8); i++) {
        char* e = *(char**)(*(char**)(self + 4) + i * 0xC);
        if (e != 0) {
            char* q = *(char**)(e + 0x10);
            if (q != 0)
                (*(void (**)(void*, char*))(*(char**)*(void**)q + 0x2C))((char*)*(void**)q, (char*)*(void**)(q + 4));
            (*(void (**)(void*, char*))(*(char**)*(void**)q + 0x2C))((char*)*(void**)q, q);
        }
        (*(void (**)(void*, char*))(*(char**)*(void**)e + 0x2C))((char*)*(void**)e, e);
    }
    (*(void (**)(void*, char*))(*(char**)*(void**)self + 0x2C))((char*)*(void**)self, (char*)*(void**)(self + 4));
    if (*(void**)((char*)lbl_1_bss_49064 + 8) == self)
        *(void**)((char*)lbl_1_bss_49064 + 8) = 0;
    if (flag > 0)
        fn_80006E00(self);
    return self;
}
}
