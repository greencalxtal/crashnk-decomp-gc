// REL unit .text 0x1814EC..0x1818F8 (fn_1_1814EC): meta field setup.
// Registers 0xF fields from the string table at lbl_1_data_1E678
// (+0xB74). The meta pointer and most pooled values live in the pool
// object at lbl_1_bss_492A8 (meta at +0x5C0; pooled words at +0x444,
// +0x470, +0x474, +0x4B0, +0x564, +0x59C); the rest are DOL globals.
// Per-field actions in order: n+0 pooled+0x444 at +0x38 and 1 at
// +0x34; n+1 pooled+0x564 likewise; n+2 pooled+0x59C at +0x38 only;
// n+3 lbl_80233B00 at +0x38 and 1 at +0x34; n+4 lbl_80232AF8 likewise;
// n+5 pooled+0x470 at +0x38 and 1 at +0x34; n+6 fn_80045A94(field, -1);
// n+7 pooled+0x474 at +0x38 and byte 0 at +0x26; n+8 pooled+0x4B0 at
// +0x38, 1 at +0x34 and 0 at +0x26; n+9/n+0xA byte 0 at +0x26 only;
// n+0xB lbl_8023EBE8 at +0x38 and 0 at +0x26; n+0xC byte 0 at +0x26
// only; n+0xD and n+0xE lbl_80232AB0 (checked lazily each time) at
// +0x38, 1 at +0x34 and 0 at +0x26. Names from +0xCB0/+0xCEC/+0xD28.
//
// EQUIVALENT (fields-init class): GC/2.7 rematerialises the string-table
// base and rotates registers vs retail; same calls and stores.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

struct Pool {
    u8 pad000[0x444];
    u32 f444;         // +0x444 pooled
    u8 pad448[0x470 - 0x448];
    u32 f470;         // +0x470 pooled
    u32 f474;         // +0x474 pooled
    u8 pad478[0x4B0 - 0x478];
    u32 f4B0;         // +0x4B0 pooled
    u8 pad4B4[0x564 - 0x4B4];
    u32 f564;         // +0x564 pooled
    u8 pad568[0x59C - 0x568];
    u32 f59C;         // +0x59C pooled
    u8 pad5A0[0x5C0 - 0x5A0];
    void* meta;       // +0x5C0
};

extern Pool lbl_1_bss_492A8;

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void fn_80045A94(void* field, s32 value);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern Glob* lbl_802329D0;
extern u32 lbl_80232AB0;
extern u32 lbl_80232AF8;
extern u32 lbl_80233B00;
extern u32 lbl_8023EBE8;
extern char lbl_1_data_1E678[];

void fn_1_1814EC() {
    Pool* pool = &lbl_1_bss_492A8;
    void* meta = pool->meta;
    char* base = lbl_1_data_1E678;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xB74, 0xF);
    u8* f0 = fn_80056674(meta, idx);
    if (pool->f444 == 0)
        pool->f444 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f0 + 0x38) = pool->f444;
    *(u8*)(f0 + 0x34) = 1;
    u8* f1 = fn_80056674(meta, idx + 1);
    if (pool->f564 == 0)
        pool->f564 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) = pool->f564;
    *(u8*)(f1 + 0x34) = 1;
    u8* f2 = fn_80056674(meta, idx + 2);
    if (pool->f59C == 0)
        pool->f59C = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f2 + 0x38) = pool->f59C;
    u8* f3 = fn_80056674(meta, idx + 3);
    if (lbl_80233B00 == 0)
        lbl_80233B00 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f3 + 0x38) = lbl_80233B00;
    *(u8*)(f3 + 0x34) = 1;
    u8* f4 = fn_80056674(meta, idx + 4);
    if (lbl_80232AF8 == 0)
        lbl_80232AF8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f4 + 0x38) = lbl_80232AF8;
    *(u8*)(f4 + 0x34) = 1;
    u8* f5 = fn_80056674(meta, idx + 5);
    if (pool->f470 == 0)
        pool->f470 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f5 + 0x38) = pool->f470;
    *(u8*)(f5 + 0x34) = 1;
    fn_80045A94(fn_80056674(meta, idx + 6), -1);
    u8* f7 = fn_80056674(meta, idx + 7);
    if (pool->f474 == 0)
        pool->f474 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f7 + 0x38) = pool->f474;
    *(u8*)(f7 + 0x26) = 0;
    u8* f8 = fn_80056674(meta, idx + 8);
    if (pool->f4B0 == 0)
        pool->f4B0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f8 + 0x38) = pool->f4B0;
    *(u8*)(f8 + 0x34) = 1;
    *(u8*)(f8 + 0x26) = 0;
    *(u8*)(fn_80056674(meta, idx + 9) + 0x26) = 0;
    *(u8*)(fn_80056674(meta, idx + 0xA) + 0x26) = 0;
    u8* fB = fn_80056674(meta, idx + 0xB);
    if (lbl_8023EBE8 == 0)
        lbl_8023EBE8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(fB + 0x38) = lbl_8023EBE8;
    *(u8*)(fB + 0x26) = 0;
    *(u8*)(fn_80056674(meta, idx + 0xC) + 0x26) = 0;
    u8* fD = fn_80056674(meta, idx + 0xD);
    if (lbl_80232AB0 == 0)
        lbl_80232AB0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(fD + 0x38) = lbl_80232AB0;
    *(u8*)(fD + 0x34) = 1;
    *(u8*)(fD + 0x26) = 0;
    u8* fE = fn_80056674(meta, idx + 0xE);
    if (lbl_80232AB0 == 0)
        lbl_80232AB0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(fE + 0x38) = lbl_80232AB0;
    *(u8*)(fE + 0x34) = 1;
    *(u8*)(fE + 0x26) = 0;
    fn_80056738(meta, base + 0xCB0, base + 0xCEC, base + 0xD28, idx);
}
}
