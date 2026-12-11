// REL unit .text 0x28A5C8..0x28A67C (inside auto/tu_28a5c8): destroys the
// 0x10-stride elements of the array from its end down to its begin (each
// element with a non-null +0xC object), then empties the array.

extern "C" {
void fn_1_247F78(void*);
void fn_1_247F74(void*);
void fn_1_236D24(void*);

void fn_1_28A5C8(char* self) {
    char* begin = *(char**)(self + 8);
    char* p = begin + (*(int*)(self + 4) << 4);
    while (p > begin) {
        p -= 0x10;
        if (*(void**)(p + 0xC) != 0) {
            fn_1_247F78(p + 4);
            void* obj = *(void**)(p + 0xC);
            fn_1_247F74(p + 4);
            fn_1_236D24(obj);
        }
    }
    *(int*)(self + 4) = 0;
}
}
