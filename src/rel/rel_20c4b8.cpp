// REL unit .text 0x20C4B8 (+ .ctors word): static initializer clearing
// three words in the lbl_1_bss_5CA40 pool (+0x334/+0x344/+0x354) and
// registering each with its destructor. Verified against the retail
// disassembly (m2c draft).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same stores and calls;
// GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
void __register_global_object(void* a, void* b, void* c);
void fn_1_1129C();
void fn_1_11140();
void fn_1_1EADE0();
void fn_1_20C4B8();
extern u8 lbl_1_bss_5CA40[];
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_20C4B8;
#pragma force_active off

extern "C" void fn_1_20C4B8() {
    u8* pool = lbl_1_bss_5CA40;
    *(u32*)(pool + 0x334) = 0;
    __register_global_object(pool + 0x334, (void*)fn_1_1129C, pool + 0x328);
    *(u32*)(pool + 0x344) = 0;
    __register_global_object(pool + 0x344, (void*)fn_1_11140, pool + 0x338);
    *(u32*)(pool + 0x354) = 0;
    __register_global_object(pool + 0x354, (void*)fn_1_1EADE0, pool + 0x348);
}
