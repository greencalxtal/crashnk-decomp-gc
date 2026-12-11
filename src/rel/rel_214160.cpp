// REL unit .text 0x214160..0x21423C (inside auto/tu_214034): swaps the +0x14
// handle into +0x18 (refcounted), clears two flag bits and drains the +0x14
// handle list.

extern "C" {
void fn_800590E4(void*);

void fn_1_214160(char* self) {
    char* o = *(char**)(self + 0x14);
    if (o != 0 && (*(unsigned*)(self + 8) & 4) == 0) {
        if (o != 0)
            *(int*)(o + 4) = *(int*)(o + 4) + 1;
        char* old = *(char**)(self + 0x18);
        if (old != 0) {
            volatile int* cnt = (int*)(old + 4);
            *cnt = *cnt - 1;
            if ((*cnt & 0x7FFFFF) == 0)
                fn_800590E4(old);
        }
        *(void**)(self + 0x18) = o;
    }
    *(unsigned*)(self + 8) &= ~4u;
    *(unsigned*)(self + 8) &= ~2u;
    while (*(void**)(self + 0x14) != 0) {
        char* p = *(char**)(self + 0x14);
        if (p != 0) {
            volatile int* cnt = (int*)(p + 4);
            *cnt = *cnt - 1;
            if ((*cnt & 0x7FFFFF) == 0)
                fn_800590E4(p);
        }
        *(void**)(self + 0x14) = 0;
    }
}
}
