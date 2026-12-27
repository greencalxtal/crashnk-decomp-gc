// REL unit .text 0x800DC..0x80114 (inside auto/tu_0800dc): if the ready byte
// at +0x1D4 is clear, fetch +0x38 through fn_1_87710; otherwise return null.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

extern "C" {
void* fn_1_87710(void*, void*);  // the key stays in r4
}

extern "C" void* fn_1_800DC(char* self, void* key) {
    if (*(unsigned char*)(self + 0x1D4) != 0)
        return 0;
    return fn_1_87710(*(void**)(self + 0x38), key);
}
