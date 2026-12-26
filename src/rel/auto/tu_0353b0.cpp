// REL unit .text 0x353B0..0x35400 (cold): fn_1_353B0, object setup.
//
// Stores arg at +0x0, the data-table pointer at +0x4, 0x12 (halfword) at +0x8,
// and two words copied from the global object lbl_1_bss_27C0 (+0x54, +0x58)
// to +0xC and +0x10. Retail writes +0x4 three times (three table addresses);
// the first two are dead stores that the compiler keeps only as references.

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define H(p, o) (*(u16*)((u8*)(p) + (o)))

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;

extern "C" void* lbl_1_bss_27C0;
extern "C" u8 lbl_1_data_1D70[];
extern "C" u8 lbl_1_data_1D54[];
extern "C" u8 lbl_1_data_39C8[];

extern "C" void* fn_1_353B0(void* obj, s32 arg) {
    W(obj, 0x0) = arg;
    P(obj, 0x4) = lbl_1_data_1D70;
    H(obj, 0x8) = 0x12;
    P(obj, 0x4) = lbl_1_data_1D54;
    P(obj, 0x4) = lbl_1_data_39C8;
    void* g = lbl_1_bss_27C0;
    W(obj, 0xC) = W(g, 0x54);
    W(obj, 0x10) = W(g, 0x58);
    return obj;
}
