// REL unit .text 0x1CDEC8..0x1CDFC4 (inside auto/tu_1cddc0): resets the pair
// state at +0x20/+0x24, releases the two refcounted handles at +0x28 and +0xC,
// destroys +0x10, runs the virtual slot 0x4C, then releases the member named
// by fn_80056688(lbl_1_data_26DA0)->+8 and clears it.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;

extern "C" {
extern char lbl_1_data_26DA0;
void fn_800590E4(void*);
void fn_1_1CE494(void*);
void* fn_80056688(void* meta, void* name);
void fn_1_1CDEC8(char* self);
}

static void release(void* p) {
    int count = *(int*)((char*)p + 4) - 1;
    *(int*)((char*)p + 4) = count;
    if ((count & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

extern "C" void fn_1_1CDEC8(char* self) {
    *(int*)(self + 0x20) = -1;
    *(u8*)(self + 0x24) = 1;
    if (*(void**)(self + 0x28) != 0)
        release(*(void**)(self + 0x28));
    *(void**)(self + 0x28) = 0;
    if (*(void**)(self + 0x0C) != 0)
        release(*(void**)(self + 0x0C));
    *(void**)(self + 0x0C) = 0;
    fn_1_1CE494(*(void**)(self + 0x10));
    void* meta = ((void* (*)(char*))(*(void***)self)[0x4C / 4])(self);
    char* table = (char*)fn_80056688(meta, &lbl_1_data_26DA0);
    int offset = *(int*)(table + 8);
    void* member = *(void**)(self + offset);
    if (member != 0)
        release(member);
    *(void**)(self + offset) = 0;
}
