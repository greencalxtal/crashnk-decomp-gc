// REL unit .text 0x13B864..0x13B8E0 (inside auto/tu_13b630): asks every object
// of the array at self+0x20 (count at +4) through virtual slot 0xA4 of its
// vtable (the vtable pointer sits at object+4) and returns whether all answered
// non-zero.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;

extern "C" int fn_1_13B864(char* self) {
    int all = 1;
    for (int i = 0; i < *(int*)(self + 4); i++) {
        char* object = *(char**)(self + 0x20 + i * 4);
        int (*method)(char*) = (int (*)(char*))(*(void***)(object + 4))[0xA4 / 4];
        if ((u8)method(object) == 0)
            all = 0;
    }
    return all;
}
