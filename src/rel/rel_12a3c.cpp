// REL unit .text 0x12A3C..0x12B3C (from tu_012a3c): one-shot lookup of a cached
// reference-counted handle. If lbl_1_bss_4684 is null: init lbl_1_data_2218, temporarily
// swap the callback word at +0x3C of *lbl_80232F98 with fn_1_12B3C, look the handle up
// with fn_800650FC, take a reference, release the previous global, store the new one,
// call fn_80065520, restore the callback and finish with fn_8004D1E8.
typedef unsigned long u32;

struct RefObj {
    void** vt;      // 0x00
    u32 rc;         // 0x04
};

struct CbHolder {
    char pad[0x3C];
    void* cb;       // 0x3C
};

extern "C" {
extern RefObj* lbl_1_bss_4684;
extern char lbl_1_data_2218[];
extern char lbl_1_rodata_1B8[];
extern CbHolder* lbl_80232F98;
extern void* lbl_802329D4;
void fn_8004D0C0(void*, const void*, int);
void fn_8004D1E8(void*);
RefObj* fn_800650FC(void*, void*);
void fn_80065520(void*, void*);
void fn_800590E4(RefObj*);
void fn_1_12B3C();

void fn_1_12A3C(void) {
    if (lbl_1_bss_4684 == 0) {
        fn_8004D0C0(lbl_1_data_2218, lbl_1_rodata_1B8, 0x13C12);
        CbHolder* h = lbl_80232F98;
        void* saved = h->cb;
        h->cb = (void*)fn_1_12B3C;
        RefObj* r = fn_800650FC(lbl_802329D4, lbl_1_data_2218);
        if (r) r->rc++;
        RefObj* old = lbl_1_bss_4684;
        if (old) {
            old->rc--;
            if ((old->rc & 0x7FFFFF) == 0) fn_800590E4(old);
        }
        lbl_1_bss_4684 = r;
        fn_80065520(lbl_802329D4, lbl_1_data_2218);
        h->cb = saved;
        fn_8004D1E8(lbl_1_data_2218);
    }
}
}
