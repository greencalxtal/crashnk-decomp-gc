// REL unit .text 0x1059CC..0x105ACC (inside auto/tu_103b9c): releases the
// elements of the array *a (count *n) through the arena object, releases the
// array itself and clears both caller slots.

extern "C" {
extern void* lbl_1_bss_730;
void* fn_1_136A10(void*, int);
void fn_800590E4(void*);

void fn_1_1059CC(char* self, void** a, int* n) {
    if (*a == 0) {
        *n = 0;
        return;
    }
    char* arena = (char*)fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 0);
    int count = *n;
    for (int i = count - 1; i >= 0; i--) {
        char* p = ((char**)*a)[i];
        if (p != 0 && *(void**)(p + 0x28) != 0) {
            char* o = *(char**)(p + 0x28);
            int c = *(int*)(o + 4) - 1;
            *(int*)(o + 4) = c;
            if ((c & 0x7FFFFF) == 0)
                fn_800590E4(o);
        }
        (*(void (**)(void*, char*))(*(char**)arena + 0x2C))(arena, ((char**)*a)[i]);
    }
    (*(void (**)(void*, void*))(*(char**)arena + 0x2C))(arena, *a);
    *a = 0;
    *n = 0;
}
}
