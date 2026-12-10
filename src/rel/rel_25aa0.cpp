// REL unit .text 0x25AA0..0x25B00 (auto/tu_025aa0).
// Field reset of a 0x79-byte object and a setter that arms the flag at 0x70
// and copies a global's +0xC word into 0x74 (or clears 0x78). Reconstructed
// from build/GCNE7D/main_rel/asm/auto/tu_025aa0.s; names are local
// placeholders, only the offsets are verified from retail.
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern char lbl_1_bss_84C0[];

void fn_1_25AA0(void* self) {
    *(u32*)((char*)self + 0x4) = 0;
    *(u32*)((char*)self + 0x8) = 0;
    *(u32*)((char*)self + 0x5C) = 0;
    *(u8*)((char*)self + 0x68) = 0;
    *(u32*)((char*)self + 0x6C) = 0;
    *(u8*)((char*)self + 0x70) = 0;
    *(u8*)((char*)self + 0x78) = 0;
}

void fn_1_25AC4(void* self, u8 value) {
    *(u8*)((char*)self + 0x68) = value;
    if (value != 0) {
        *(u8*)((char*)self + 0x70) = 1;
        char* a = *(char**)lbl_1_bss_84C0;
        char* b = *(char**)(a + 4);
        *(u32*)((char*)self + 0x74) = *(u32*)(b + 0xC);
    } else {
        *(u8*)((char*)self + 0x78) = 0;
    }
}

}
