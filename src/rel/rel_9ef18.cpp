// REL unit .text 0x9EF18..0x9EF70 (inside auto/tu_09ede4): releases the
// refcounted handle at +4 and clears the slot.

extern "C" {
void fn_800590E4(void*);

void fn_1_9EF18(char* self) {
    char* o = *(char**)(self + 4);
    if (o != 0) {
        int c = *(int*)(o + 4) - 1;
        *(int*)(o + 4) = c;
        if ((c & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
    *(void**)(self + 4) = 0;
}
}
