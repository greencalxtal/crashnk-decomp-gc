// REL unit .text 0x169144..0x1691E0 (inside auto/tu_1690b4): deleting
// destructor: tears down the base, then releases the singleton at
// lbl_1_bss_49064 through fn_1_176610 and vtable slot 0x2C, and deletes self
// when flag > 0.

extern "C" {
extern void* lbl_1_bss_49064;
void fn_1_169420(char*);
void fn_1_176610(void*, int);
void fn_80006E00(void*);

char* fn_1_169144(char* self, short flag) {
    if (self != 0) {
        fn_1_169420(self);
        char* g = (char*)lbl_1_bss_49064;
        if (g != 0) {
            void* obj = *(void**)g;
            fn_1_176610(g, -1);
            (*(void (**)(void*, char*))(*(char**)obj + 0x2C))(obj, g);
            lbl_1_bss_49064 = 0;
        }
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}
}
