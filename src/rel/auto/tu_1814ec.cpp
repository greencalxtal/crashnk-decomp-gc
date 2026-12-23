// REL unit .text 0x1814EC-0x1818F8 (Level data and scene object classes).
// fn_1_1814EC resolves the root meta object at bss+0x5C0, then for slots
// idx..idx+14 gets a slot from fn_80056674 and stores the cached value
// (lazy globals from *lbl_802329D0 +0x34) into +0x38 with the flag bytes
// +0x34 / +0x26 that retail sets. It ends with fn_80056738 on the last slot.
//
// EQUIVALENT, not matching: same calls, argument values, offsets and branch
// structure as build/GCNE7D/main_rel/asm/auto/tu_1814ec.s; register allocation differs.

typedef unsigned char u8;
typedef signed int s32;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
extern char lbl_1_bss_492A8;
extern char lbl_1_data_1E678;
extern void* lbl_802329D0;
extern void* lbl_80233B00;
extern void* lbl_80232AF8;
extern void* lbl_8023EBE8;
extern void* lbl_80232AB0;

s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void* fn_800575B0(void* arg);
void fn_80045A94(void* f, s32 a);
void fn_80056738(void* object, void* a, void* b, void* c, s32 value);

static void* init_global(void) {
    return fn_800575B0(P(lbl_802329D0, 0x34));
}

void fn_1_1814EC(void) {
    u8* g = (u8*)&lbl_1_bss_492A8;
    u8* d = (u8*)&lbl_1_data_1E678;
    void* root = P(g, 0x5C0);
    s32 idx = fn_80056B18(root);
    fn_800566BC(root, d + 0xB74, 0xF);

    void* s = fn_80056674(root, idx);
    if (P(g, 0x444) == 0) P(g, 0x444) = init_global();
    P(s, 0x38) = P(g, 0x444);
    B(s, 0x34) = 1;

    s = fn_80056674(root, idx + 1);
    if (P(g, 0x564) == 0) P(g, 0x564) = init_global();
    P(s, 0x38) = P(g, 0x564);
    B(s, 0x34) = 1;

    s = fn_80056674(root, idx + 2);
    if (P(g, 0x59C) == 0) P(g, 0x59C) = init_global();
    P(s, 0x38) = P(g, 0x59C);

    s = fn_80056674(root, idx + 3);
    if (lbl_80233B00 == 0) lbl_80233B00 = init_global();
    P(s, 0x38) = lbl_80233B00;
    B(s, 0x34) = 1;

    s = fn_80056674(root, idx + 4);
    if (lbl_80232AF8 == 0) lbl_80232AF8 = init_global();
    P(s, 0x38) = lbl_80232AF8;
    B(s, 0x34) = 1;

    s = fn_80056674(root, idx + 5);
    if (P(g, 0x470) == 0) P(g, 0x470) = init_global();
    P(s, 0x38) = P(g, 0x470);
    B(s, 0x34) = 1;

    s = fn_80056674(root, idx + 6);
    fn_80045A94(s, -1);

    s = fn_80056674(root, idx + 7);
    if (P(g, 0x474) == 0) P(g, 0x474) = init_global();
    P(s, 0x38) = P(g, 0x474);
    B(s, 0x26) = 0;

    s = fn_80056674(root, idx + 8);
    if (P(g, 0x4B0) == 0) P(g, 0x4B0) = init_global();
    P(s, 0x38) = P(g, 0x4B0);
    B(s, 0x34) = 1;
    B(s, 0x26) = 0;

    B(fn_80056674(root, idx + 9), 0x26) = 0;
    B(fn_80056674(root, idx + 10), 0x26) = 0;

    s = fn_80056674(root, idx + 11);
    if (lbl_8023EBE8 == 0) lbl_8023EBE8 = init_global();
    P(s, 0x38) = lbl_8023EBE8;
    B(s, 0x26) = 0;

    B(fn_80056674(root, idx + 12), 0x26) = 0;

    s = fn_80056674(root, idx + 13);
    if (lbl_80232AB0 == 0) lbl_80232AB0 = init_global();
    P(s, 0x38) = lbl_80232AB0;
    B(s, 0x34) = 1;
    B(s, 0x26) = 0;

    s = fn_80056674(root, idx + 14);
    if (lbl_80232AB0 == 0) lbl_80232AB0 = init_global();
    P(s, 0x38) = lbl_80232AB0;
    B(s, 0x34) = 1;
    B(s, 0x26) = 0;

    fn_80056738(root, d + 0xCB0, d + 0xCEC, d + 0xD28, idx);
}
}
