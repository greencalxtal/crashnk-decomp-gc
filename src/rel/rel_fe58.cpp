// REL unit .text 0xFE58..0xFF3C (inside auto/tu_00fc8c): deleting destructor:
// releases the global handle, tears down the member at +8 (three calls and a
// vtable slot 0x2C), releases the refcounted handle at +0xC, then deletes self
// when flag > 0.

extern "C" {
extern void* lbl_1_bss_4608;
void fn_800590E4(void*);
void fn_1_ACF74(void*);
void fn_1_ADE3C(void*);
void fn_1_AC914(void*, int);
void fn_80006E00(void*);

char* fn_1_FE58(char* self, short flag) {
    if (self != 0) {
        char* g = (char*)lbl_1_bss_4608;
        int c = *(int*)(g + 4) - 1;
        *(int*)(g + 4) = c;
        if ((c & 0x7FFFFF) == 0)
            fn_800590E4(g);
        lbl_1_bss_4608 = 0;
        fn_1_ACF74(*(void**)(self + 8));
        fn_1_ADE3C(*(void**)(self + 8));
        fn_1_AC914(*(void**)(self + 8), -1);
        void* owner = *(void**)self;
        (*(void (**)(void*, void*))(*(char**)owner + 0x2C))(owner, *(void**)(self + 8));
        char* r = *(char**)(self + 0xC);
        if (r != 0) {
            int c2 = *(int*)(r + 4) - 1;
            *(int*)(r + 4) = c2;
            if ((c2 & 0x7FFFFF) == 0)
                fn_800590E4(r);
        }
    }
    if (flag > 0)
        fn_80006E00(self);
    return self;
}
}
