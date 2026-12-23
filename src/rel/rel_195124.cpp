// REL unit .text 0x195124-0x1951F0 (fn_1_195124): fetch the meta-object handle
// from lbl_1_bss_4A224, look up its index, register the two name strings and
// the cached handle (lbl_1_bss_4A22C, filled from the global at lbl_802329D0
// +0x34 on first use) into the slot the index returns, then hand off to
// fn_80056738.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, argument values,
// offsets (+0x34 byte flag, +0x38 handle) and branch structure; register
// allocation differs.

typedef unsigned char u8;
typedef signed int s32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
extern void* lbl_1_bss_4A224;
extern void* lbl_1_bss_4A22C;
extern void* lbl_802329D0;
extern char lbl_1_data_20160[];

void* fn_80056B18(void* meta);
void fn_800566BC(void* meta, char* name, s32 count);
void* fn_80056674(void* meta, void* index);
void* fn_800575B0(void* arg);
void fn_80056738(void* meta, char* a, char* b, char* c, void* index);
}

extern "C" void fn_1_195124(void) {
    char* data = lbl_1_data_20160;
    void* meta = lbl_1_bss_4A224;
    void* index = fn_80056B18(meta);
    void* slot;

    fn_800566BC(meta, data + 0xD3C, 1);
    slot = fn_80056674(meta, index);
    if (lbl_1_bss_4A22C == 0) {
        lbl_1_bss_4A22C = fn_800575B0(P(lbl_802329D0, 0x34));
    }
    P(slot, 0x38) = lbl_1_bss_4A22C;
    B(slot, 0x34) = 1;
    fn_80056738(meta, data + 0xD40, data + 0xD44, data + 0xD48, index);
}
