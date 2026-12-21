// REL unit .text 0x21AEC..0x21BAC (auto/tu_021aec, "Input and controls"):
// copy up to three optional source words into the object at +0x8/+0xC/+0x10,
// look up two entries in the singleton's sub-table at +0x754 with those words,
// and store the results in the embedded slot block at +0x14 (ids at slot+0x158
// via fn_1_21668, floats at slot+0x154 via fn_1_2128C).
//
// Retail order: singleton lookup first, then the three copies, then the table
// lookup for ids, its store, the table lookup for floats, its store.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
void* fn_1_20C84(void* singleton);                    // returns singleton + 0x754
void* fn_1_22B0C(void* base, u32 a, u32 b, u32 c);    // ids table walk (stride 0x32C, count +0x6A90)
void* fn_1_22C00(void* base, u32 a, u32 b, u32 c);    // floats table walk (stride 0x228, count +0x6A94)
void fn_1_21668(void* slot, void* ids);               // slot[+0x158] = ids
void fn_1_2128C(void* slot, void* floats);            // slot[+0x154] = floats
}

extern "C" void* lbl_1_bss_7178;

extern "C" void fn_1_21AEC(u8* self, const u32* a, const u32* b, const u32* c) {
    u8* base = (u8*)fn_1_20C84(lbl_1_bss_7178);
    if (a != 0) {
        *(u32*)(self + 0x8) = *a;
    }
    if (b != 0) {
        *(u32*)(self + 0xC) = *b;
    }
    if (c != 0) {
        *(u32*)(self + 0x10) = *c;
    }
    fn_1_21668(self + 0x14, fn_1_22B0C(base, *(u32*)(self + 0xC), *(u32*)(self + 0x8), *(u32*)(self + 0x10)));
    fn_1_2128C(self + 0x14, fn_1_22C00(base, *(u32*)(self + 0xC), *(u32*)(self + 0x8), *(u32*)(self + 0x10)));
}
