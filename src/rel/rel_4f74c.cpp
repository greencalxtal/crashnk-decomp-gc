// main_rel unit .text 0x4F74C-0x4F77C
//
// fn_1_4F74C: copies lbl_84C0->+0x0C->+0x0C into lbl_12C5C->+0x74 and sets
// the flag byte at +0x78 to 1.

typedef unsigned char u8;
typedef unsigned int u32;

struct Mid {
    u8 pad00[0x0C];
    u32 val;  // 0x0C
};

struct Root {
    u8 pad00[0x0C];
    Mid* mid;  // 0x0C
};

extern "C" {
extern Root* lbl_1_bss_84C0;
extern void* lbl_1_bss_12C5C;
}

extern "C" void fn_1_4F74C(void) {
    u8* blk = (u8*)lbl_1_bss_12C5C;
    *(u32*)(blk + 0x74) = lbl_1_bss_84C0->mid->val;
    blk[0x78] = 1;
}
