// REL unit .text 0x247BC..0x24824 (part of tu_0247bc).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
//  - fn_1_247BC copies the float returned by the argument's vtable +0x3C
//    into +0x9C of the object.
//  - fn_1_247FC compares the argument's +0x14 word with +0x194 of the object
//    behind lbl_1_bss_28B0 and stores the unsigned result as a byte.

typedef unsigned int u32;
typedef unsigned char u8;

extern "C" void* lbl_1_bss_28B0;

static void** vt(void* o) { return *(void***)o; }

extern "C" void fn_1_247BC(void* self, void* o) {
    *(float*)((char*)self + 0x9C) = ((float (*)(void*))vt(o)[0x3C / 4])(o);
}

extern "C" void fn_1_247FC(u8* out, void* o) {
    void* g = lbl_1_bss_28B0;
    *out = (u32)*(u32*)((char*)o + 0x14) >= (u32)*(u32*)((char*)g + 0x194);
}
