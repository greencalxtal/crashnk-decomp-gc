// REL unit .text 0x11458..0x11510 (inside auto/tu_011310): releases the three
// refcounted handles at +0x1C, +0x20 and +0x24 and clears each slot.

extern "C" {
void fn_800590E4(void*);

void fn_1_11458(char* self) {
    char* o = *(char**)(self + 0x1C);
    if (o != 0) {
        int c = *(int*)(o + 4) - 1;
        *(int*)(o + 4) = c;
        if ((c & 0x7FFFFF) == 0)
            fn_800590E4(o);
        *(void**)(self + 0x1C) = 0;
    }
    o = *(char**)(self + 0x20);
    if (o != 0) {
        int c = *(int*)(o + 4) - 1;
        *(int*)(o + 4) = c;
        if ((c & 0x7FFFFF) == 0)
            fn_800590E4(o);
        *(void**)(self + 0x20) = 0;
    }
    o = *(char**)(self + 0x24);
    if (o != 0) {
        int c = *(int*)(o + 4) - 1;
        *(int*)(o + 4) = c;
        if ((c & 0x7FFFFF) == 0)
            fn_800590E4(o);
        *(void**)(self + 0x24) = 0;
    }
}
}
