// REL unit .text 0x9ECE4..0x9ED90 (inside auto/tu_09eb70): destructor: virtual
// release of the +0x28 object, detach of the +4 handle (refcounted), then
// optional free.

extern "C" {
void fn_1_9EF18(void*);
void fn_800590E4(void*);
void fn_80006E00(void*);

char* fn_1_9ECE4(char* self, short mode) {
    if (self != 0) {
        char* obj = *(char**)(self + 0x28);
        (*(void (**)(char*))(*(char**)(*(char**)obj + 4) + 8))(obj);
        *(void**)(self + 0x28) = 0;
        fn_1_9EF18(self);
        volatile int spin = 8;
        while (spin--)
            ;
        if (*(void**)(self + 4) != 0) {
            volatile int* count = (int*)(*(char**)(self + 4) + 4);
            *count = *count - 1;
            if ((*count & 0x7FFFFF) == 0)
                fn_800590E4(*(void**)(self + 4));
        }
        if ((short)mode > 0)
            fn_80006E00(self);
    }
    return self;
}
}
