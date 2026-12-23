// main_rel unit .text 0x1B1AC4..0x1B21D0 (GUI/front-end): three functions, 1804 B.
//
//  fn_1_1B1AC4 (320 B): screen setup. Two virtual calls on the object returned
//    by fn_1_136A10 (vtable +0x6C, then +0x1C with 0x1040 giving a buffer),
//    fn_1_1D4598(slot 0x6C result, a, b), a switch on the record kind at +0x60 that runs
//    fn_1_1CD178 on one of three tables, then fn_1_1B1C04 with the flag at +0x4F9
//    raised around it. Returns 1.
//  fn_1_1B1C04 (116 B): lazily caches fn_1_1B1C78(p, arg) in bss+0x502AC, where
//    p is the vtable +0x1C call with 0x38C on arg.
//  fn_1_1B1C78 (1368 B): fills the record: the value at +0 is stored, 45 sub
//    setups run over the table at lbl_1_data_26880 (+4 .. +0x374, stride 0x14),
//    and the pointer block at +0x388 and the self-relative pointers (+0x14 ..
//    +0x384) are set from lbl_1_data_251E8. Returns self.
//
// Offsets, calls and arguments from the retail disassembly. The 45 setup calls
// are written out in retail order; each setup takes (this + off, table[i]).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define NULL 0

extern "C" {
void fn_1_1CD178(void* p);
void fn_1_1D4598(void* count, void* size, void* b);
void* fn_1_136A10(void*, s32);
void* fn_1_1B1C78(void* self, void* value);
void* fn_1_1B1C04(void* arg);

void fn_1_1B86EC(void*, u32);
void fn_1_1B84A4(void*, u32);
void fn_1_1B825C(void*, u32);
void fn_1_1B8014(void*, u32);
void fn_1_1B7DCC(void*, u32);
void fn_1_1B7B84(void*, u32);
void fn_1_1B793C(void*, u32);
void fn_1_1B76F4(void*, u32);
void fn_1_1B74AC(void*, u32);
void fn_1_1B7264(void*, u32);
void fn_1_1B701C(void*, u32);
void fn_1_1B6DD4(void*, u32);
void fn_1_1B6B8C(void*, u32);
void fn_1_1B6944(void*, u32);
void fn_1_1B66FC(void*, u32);
void fn_1_1B64B4(void*, u32);
void fn_1_1B626C(void*, u32);
void fn_1_1B6024(void*, u32);
void fn_1_1B5DDC(void*, u32);
void fn_1_1B5B94(void*, u32);
void fn_1_1B594C(void*, u32);
void fn_1_1B5704(void*, u32);
void fn_1_1B54BC(void*, u32);
void fn_1_1B5274(void*, u32);
void fn_1_1B502C(void*, u32);
void fn_1_1B4DE4(void*, u32);
void fn_1_1B4B9C(void*, u32);
void fn_1_1B4954(void*, u32);
void fn_1_1B470C(void*, u32);
void fn_1_1B44C4(void*, u32);
void fn_1_1B427C(void*, u32);
void fn_1_1B4034(void*, u32);
void fn_1_1B3DEC(void*, u32);
void fn_1_1B3BA4(void*, u32);
void fn_1_1B395C(void*, u32);
void fn_1_1B3714(void*, u32);
void fn_1_1B34CC(void*, u32);
void fn_1_1B3284(void*, u32);
void fn_1_1B303C(void*, u32);
void fn_1_1B2DF4(void*, u32);
void fn_1_1B2BAC(void*, u32);
void fn_1_1B2964(void*, u32);
void fn_1_1B271C(void*, u32);
void fn_1_1B24D4(void*, u32);
void fn_1_1B228C(void*, u32);

extern void* lbl_1_bss_730;
extern void* lbl_1_bss_28B0;
extern char lbl_1_bss_4CBF8[];
extern char lbl_1_data_24ED0[];
extern char lbl_1_data_251E8[];
extern u32 lbl_1_data_26880[];
extern u32 lbl_1_bss_502AC;
}

// Virtual call through vtable slot `off` (retail: lwz r12,0(obj); lwz r12,off(r12)).
typedef void* (*VirtFn)(void*, u32);
static void* vcall(void* obj, u32 off, u32 arg) {
    void** vt = *(void***)obj;
    return ((VirtFn)vt[off / sizeof(void*)])(obj, arg);
}

extern "C" {

s32 fn_1_1B1AC4(void* a, void* b) {
    u8* st = (u8*)lbl_1_bss_4CBF8;
    void* obj;
    void* buf;
    s32 kind;

    obj = fn_1_136A10(*(void**)((u8*)lbl_1_bss_730 + 0x54), 1);
    fn_1_1D4598(vcall(obj, 0x6C, 0), a, b);

    obj = fn_1_136A10(*(void**)((u8*)lbl_1_bss_730 + 0x54), 1);
    buf = vcall(obj, 0x1C, 0x1040);
    *(void**)(st + 0x4FC) = buf;
    *(u8**)(st + 0x500) = (u8*)buf + 0x1000;
    *(u32*)(st + 0x504) = 0;
    *(u32*)(st + 0x508) = 0;

    kind = *(s32*)((u8*)lbl_1_bss_28B0 + 0x60);
    if (kind == 6) {
        fn_1_1CD178((u8*)lbl_1_data_24ED0 + 0xE8);
    } else if (kind > 6) {
        if (kind == 10) {
            fn_1_1CD178((u8*)lbl_1_data_24ED0 + 0xBC);
        }
    } else if (kind == 2) {
        fn_1_1CD178((u8*)lbl_1_data_24ED0 + 0xD4);
    }

    *(u8*)(st + 0x4F9) = 1;
    obj = fn_1_136A10(*(void**)((u8*)lbl_1_bss_730 + 0x54), 1);
    fn_1_1B1C04(obj);
    *(u8*)(st + 0x4F9) = 0;
    return 1;
}

void* fn_1_1B1C04(void* arg) {
    if (lbl_1_bss_502AC == 0) {
        void** vt = *(void***)arg;
        void* p = ((VirtFn)vt[7])(arg, 0x38C);
        if (p != NULL) {
            p = fn_1_1B1C78(p, arg);
        }
        lbl_1_bss_502AC = (u32)p;
    }
    return (void*)lbl_1_bss_502AC;
}

void* fn_1_1B1C78(void* self, void* value) {
    u8* obj = (u8*)self;
    u32* tbl = lbl_1_data_26880;

    *(void**)obj = value;
    fn_1_1B86EC(obj + 0x4, tbl[0]);
    fn_1_1B84A4(obj + 0x18, tbl[1]);
    fn_1_1B825C(obj + 0x2C, tbl[2]);
    fn_1_1B8014(obj + 0x40, tbl[3]);
    fn_1_1B7DCC(obj + 0x54, tbl[4]);
    fn_1_1B7B84(obj + 0x68, tbl[5]);
    fn_1_1B793C(obj + 0x7C, tbl[6]);
    fn_1_1B76F4(obj + 0x90, tbl[7]);
    fn_1_1B74AC(obj + 0xA4, tbl[8]);
    fn_1_1B7264(obj + 0xB8, tbl[9]);
    fn_1_1B701C(obj + 0xCC, tbl[10]);
    fn_1_1B6DD4(obj + 0xE0, tbl[11]);
    fn_1_1B6B8C(obj + 0xF4, tbl[12]);
    fn_1_1B6944(obj + 0x108, tbl[13]);
    fn_1_1B66FC(obj + 0x11C, tbl[14]);
    fn_1_1B64B4(obj + 0x130, tbl[15]);
    fn_1_1B626C(obj + 0x144, tbl[16]);
    fn_1_1B6024(obj + 0x158, tbl[17]);
    fn_1_1B5DDC(obj + 0x16C, tbl[18]);
    fn_1_1B5B94(obj + 0x180, tbl[19]);
    fn_1_1B594C(obj + 0x194, tbl[20]);
    fn_1_1B5704(obj + 0x1A8, tbl[21]);
    fn_1_1B54BC(obj + 0x1BC, tbl[22]);
    fn_1_1B5274(obj + 0x1D0, tbl[23]);
    fn_1_1B502C(obj + 0x1E4, tbl[24]);
    fn_1_1B4DE4(obj + 0x1F8, tbl[25]);
    fn_1_1B4B9C(obj + 0x20C, tbl[26]);
    fn_1_1B4954(obj + 0x220, tbl[27]);
    fn_1_1B470C(obj + 0x234, tbl[28]);
    fn_1_1B44C4(obj + 0x248, tbl[29]);
    fn_1_1B427C(obj + 0x25C, tbl[30]);
    fn_1_1B4034(obj + 0x270, tbl[31]);
    fn_1_1B3DEC(obj + 0x284, tbl[32]);
    fn_1_1B3BA4(obj + 0x298, tbl[33]);
    fn_1_1B395C(obj + 0x2AC, tbl[34]);
    fn_1_1B3714(obj + 0x2C0, tbl[35]);
    fn_1_1B34CC(obj + 0x2D4, tbl[36]);
    fn_1_1B3284(obj + 0x2E8, tbl[37]);
    fn_1_1B303C(obj + 0x2FC, tbl[38]);
    fn_1_1B2DF4(obj + 0x310, tbl[39]);
    fn_1_1B2BAC(obj + 0x324, tbl[40]);
    fn_1_1B2964(obj + 0x338, tbl[41]);
    fn_1_1B271C(obj + 0x34C, tbl[42]);
    fn_1_1B24D4(obj + 0x360, tbl[43]);
    fn_1_1B228C(obj + 0x374, tbl[44]);

    // Pointer block: each slot is an address inside the table at lbl_1_data_251E8.
    u8* base = (u8*)lbl_1_data_251E8;
    *(u8**)(obj + 0x388) = base + 0x000;
    *(u8**)(obj + 0x014) = base + 0x008;
    *(u8**)(obj + 0x028) = base + 0x014;
    *(u8**)(obj + 0x03C) = base + 0x020;
    *(u8**)(obj + 0x050) = base + 0x02C;
    *(u8**)(obj + 0x064) = base + 0x038;
    *(u8**)(obj + 0x078) = base + 0x044;
    *(u8**)(obj + 0x08C) = base + 0x050;
    *(u8**)(obj + 0x0A0) = base + 0x05C;
    *(u8**)(obj + 0x0B4) = base + 0x068;
    *(u8**)(obj + 0x0C8) = base + 0x074;
    *(u8**)(obj + 0x0DC) = base + 0x080;
    *(u8**)(obj + 0x0F0) = base + 0x08C;
    *(u8**)(obj + 0x104) = base + 0x098;
    *(u8**)(obj + 0x118) = base + 0x0A4;
    *(u8**)(obj + 0x12C) = base + 0x0B0;
    *(u8**)(obj + 0x140) = base + 0x0BC;
    *(u8**)(obj + 0x154) = base + 0x0C8;
    *(u8**)(obj + 0x168) = base + 0x0D4;
    *(u8**)(obj + 0x17C) = base + 0x0E0;
    *(u8**)(obj + 0x190) = base + 0x0EC;
    *(u8**)(obj + 0x1A4) = base + 0x0F8;
    *(u8**)(obj + 0x1B8) = base + 0x104;
    *(u8**)(obj + 0x1CC) = base + 0x110;
    *(u8**)(obj + 0x1E0) = base + 0x11C;
    *(u8**)(obj + 0x1F4) = base + 0x128;
    *(u8**)(obj + 0x208) = base + 0x134;
    *(u8**)(obj + 0x21C) = base + 0x140;
    *(u8**)(obj + 0x230) = base + 0x14C;
    *(u8**)(obj + 0x244) = base + 0x158;
    *(u8**)(obj + 0x258) = base + 0x164;
    *(u8**)(obj + 0x26C) = base + 0x170;
    *(u8**)(obj + 0x280) = base + 0x17C;
    *(u8**)(obj + 0x294) = base + 0x188;
    *(u8**)(obj + 0x2A8) = base + 0x194;
    *(u8**)(obj + 0x2BC) = base + 0x1A0;
    *(u8**)(obj + 0x2D0) = base + 0x1AC;
    *(u8**)(obj + 0x2E4) = base + 0x1B8;
    *(u8**)(obj + 0x2F8) = base + 0x1C4;
    *(u8**)(obj + 0x30C) = base + 0x1D0;
    *(u8**)(obj + 0x320) = base + 0x1DC;
    *(u8**)(obj + 0x334) = base + 0x1E8;
    *(u8**)(obj + 0x348) = base + 0x1F4;
    *(u8**)(obj + 0x35C) = base + 0x200;
    *(u8**)(obj + 0x370) = base + 0x20C;
    *(u8**)(obj + 0x384) = base + 0x218;
    return self;
}

}
