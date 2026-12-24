// ig unit .text 0x801AFB4C-0x801AFB6C
// fn_801AFB4C: returns 1 when the word at +0x58 is nonzero (neg/or/srwi).
// fn_801AFB60: stores the two arguments at +0x58 and +0x5C.

extern "C" int fn_801AFB4C(void* a0) {
    unsigned int x = *(unsigned int*)((char*)a0 + 0x58);
    return (-x | x) >> 31;
}

extern "C" void fn_801AFB60(void* a0, int a1, int a2) {
    *(int*)((char*)a0 + 0x58) = a1;
    *(int*)((char*)a0 + 0x5C) = a2;
}
