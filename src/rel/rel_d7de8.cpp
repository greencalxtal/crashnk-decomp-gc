// REL unit .text 0xD7DE8..0xD7E7C (inside auto/tu_0d7d44): destructor: vtable
// pair, release of the owned object at +0x10 (with its virtual slot 0x2C),
// detach of the embedded handle at +4, optional free.

extern "C" {
extern char lbl_1_data_121C0[];
void fn_1_13AE44(void*, int);
void fn_1_AE80C(void*, int);
void fn_80006E00(void*);

char* fn_1_D7DE8(char* self, short mode) {
    if (self != 0) {
        *(void**)(self + 0xC) = lbl_1_data_121C0;
        *(void**)(self + 4) = lbl_1_data_121C0 + 8;
        char* obj = *(char**)(self + 0x10);
        fn_1_13AE44(obj, -1);
        (*(void (**)(void*, char*))(*(char**)*(void**)obj + 0x2C))(*(void**)obj, obj);
        fn_1_AE80C(self + 4, 0);
        if ((short)mode > 0)
            fn_80006E00(self);
    }
    return self;
}
}
