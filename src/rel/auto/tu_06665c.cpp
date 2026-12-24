// main_rel unit .text 0x6665C-0x66848
// fn_1_6665C: dispatch on the mode word at +0x50 of the object at
// lbl_1_bss_27C0. Each mode runs one to three table entries of lbl_1_data_CE70;
// every entry calls fn_1_66928, fn_1_671E8 and fn_1_674E0 on (self, entry).
//
// EQUIVALENT candidate: same calls, arguments and branch structure as retail.
// Offsets past the named fields of struct Drv are raw (WORD macro).

#include "rel/drv_64170.h"

#define WORD(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" {
void fn_1_66928(void* arg0, void* arg1);
void fn_1_671E8(Drv* self, void* p);
void fn_1_674E0(Drv* self, void* p);

extern u8* lbl_1_bss_27C0;
extern char lbl_1_data_CE70[];
}

static void entry(Drv* self, u8* base, u32 off) {
    void* p = base + off;
    fn_1_66928(self, p);
    fn_1_671E8(self, p);
    fn_1_674E0(self, p);
}

extern "C" void fn_1_6665C(Drv* self) {
    u8* base = (u8*)lbl_1_data_CE70;
    int mode = (int)WORD(lbl_1_bss_27C0, 0x50);

    switch (mode) {
    case 2: case 3: case 4:
        entry(self, base, 0x4);
        break;
    case 5: case 6: case 7:
        entry(self, base, 0xC);
        break;
    case 8: case 9: case 10:
        entry(self, base, 0x14);
        entry(self, base, 0x2C);
        break;
    case 11: case 12: case 13:
        entry(self, base, 0x1C);
        entry(self, base, 0x34);
        entry(self, base, 0x40);
        break;
    case 0x14:
        entry(self, base, 0x24);
        entry(self, base, 0x4C);
        entry(self, base, 0x58);
        break;
    default:
        break;
    }
}
