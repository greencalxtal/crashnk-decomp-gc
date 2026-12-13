// REL unit .text 0x1D634C..0x1D67A8 (from tu_1d634c).
//
// fn_1_1D634C(void): base53298 = &lbl_1_bss_53298 (r31),
//   base27FC8 = &lbl_1_data_27FC8 (r30); *(base+0x384) = 0; do {
//   *(base+0x388+i*4) = -1; fn_800A6E3C(base+0x3B0+i*0x40,
//   &lbl_802399F0); } while (++i < 0xA); then interleaved stores
//   and releases in retail order: *(base+0x630) = 0;
//   *(27FC8+0xBC) = *(27FC8+0xC0) = -1; +0x634/+0x638/+0x63C/
//   +0x640/+0x64C/+0x648 = 0; *(u8*)(base+0x650) = 0 (byte);
//   *(u8*)(27FC8+0xC4) = 1 (byte); release+clear +0x660, +0x670,
//   +0x680, +0x690, +0x6A0; +0x6A4 = +0x6A8 = 0; *(27FC8+0xC8) = -1.
// fn_1_1D6508(arg0): fn_1_1DA200(); if *lbl_1_bss_53938 == 0:
//   var27 = (*lbl_1_bss_53944 == 1) ? *(lbl_1_bss_730+0x60) : 0;
//   s8 flags var31/var24 = 0; if fn_1_1DA200() == 1: spC =
//   fn_8005C2D4(var27); created = spC; var31 = 1; else sp8 =
//   fn_8005C2D4(0); created = sp8; var24 = 1; addref created if
//   set; release *53938 if set; *53938 = created;
//   if (var24 && sp8) release sp8; if (var31 && spC) release spC.
//   Clear list *53938 (release items, zero items, count = 0).
//   if fn_1_1D8044() != -1: fn_1_1DA200(); temp30 =
//   *(arg0->f1C->items + fn_1_1D8044()*4) (second 8044 call);
//   cur = temp30; loop: if cur: idx = *(cur+0x34) + (*(cur+0x2C)
//   + *(cur+0x30)); cnt = *(cur->f1C+8); fn_1_1DA200(); while
//   idx < cnt: fn_8005BE88(*53938, *(cur->f1C->items + idx*4));
//   idx++; if i2 >= *(temp30->f28+8): return; cur =
//   *(temp30->f28->items + i2*4); fn_1_1DA200(); i2++.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct G53298 {
    char pad0[0x384];
    s32 f384;        // 0x384
    s32 arr388[10];  // 0x388
    char arr3B0[0x280];  // 0x3B0
    s32 f630;        // 0x630
    s32 f634;
    s32 f638;
    s32 f63C;
    s32 f640;        // 0x640
    char pad644[4];
    s32 f648;        // 0x648
    s32 f64C;        // 0x64C
    u8 f650;         // 0x650 (byte)
    char pad651[0xF];
    RefObj* f660;    // 0x660
    char pad664[0xC];
    RefObj* f670;    // 0x670
    char pad674[0xC];
    RefObj* f680;    // 0x680
    char pad684[0xC];
    RefObj* f690;    // 0x690
    char pad694[0xC];
    RefObj* f6A0;    // 0x6A0
    s32 f6A4;        // 0x6A4
    s32 f6A8;        // 0x6A8
};

struct G27FC8 {
    char pad0[0xBC];
    s32 fBC;  // 0xBC
    s32 fC0;  // 0xC0
    u8 fC4;   // 0xC4 (byte)
    char padC5[3];
    s32 fC8;  // 0xC8
};

struct List {
    char pad0[8];
    s32 f8;          // 0x08
    char padC[4];
    RefObj** items;  // 0x10
};

extern "C" {
extern G53298 lbl_1_bss_53298;
extern G27FC8 lbl_1_data_27FC8;
extern char lbl_802399F0[];
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_53938;
extern s32 lbl_1_bss_53944;
void fn_800A6E3C(void* a, void* b);
void fn_800590E4(void* p);
s32 fn_1_1DA200(void);
void* fn_8005C2D4(s32 a);
s32 fn_1_1D8044(void);
s32 fn_8005BE88(void* a, void* b);
}

static inline void refAdd(void* p) {
    if (p != 0) {
        ((RefObj*)p)->refs = ((RefObj*)p)->refs + 1;
    }
}

static inline void refRelease(void* p) {
    if (p != 0) {
        RefObj* r = (RefObj*)p;
        r->refs = r->refs - 1;
        if ((r->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_1D634C(void) {
    G53298* base = &lbl_1_bss_53298;
    G27FC8* base2 = &lbl_1_data_27FC8;
    s32 i;
    s32 off1;
    s32 off2;

    base->f384 = 0;
    i = 0;
    off1 = 0;
    off2 = 0;
    do {
        *(s32*)((char*)base->arr388 + off1) = -1;
        fn_800A6E3C(base->arr3B0 + off2, lbl_802399F0);
        i++;
        off1 += 4;
        off2 += 0x40;
    } while (i < 0xA);
    base->f630 = 0;
    base2->fBC = -1;
    base2->fC0 = -1;
    base->f634 = 0;
    base->f638 = 0;
    base->f63C = 0;
    base->f640 = 0;
    base->f64C = 0;
    base->f648 = 0;
    base->f650 = 0;
    base2->fC4 = 1;
    refRelease(base->f660);
    base->f660 = 0;
    refRelease(base->f670);
    base->f670 = 0;
    refRelease(base->f680);
    base->f680 = 0;
    refRelease(base->f690);
    base->f690 = 0;
    refRelease(base->f6A0);
    base->f6A0 = 0;
    base->f6A4 = 0;
    base->f6A8 = 0;
    base2->fC8 = -1;
}

extern "C" void fn_1_1D6508(void* arg0) {
    void* spC = 0;
    void* sp8 = 0;
    s8 var31 = 0;
    s8 var24 = 0;
    void* created;
    List* list;
    s32 i;
    s32 off;
    s32 count;
    s32 idx;
    s32 i2;
    s32 off2;
    void* temp30;
    void* cur;

    fn_1_1DA200();
    if (lbl_1_bss_53938 == 0) {
        s32 var27 = (lbl_1_bss_53944 == 1)
                        ? *(s32*)((char*)lbl_1_bss_730 + 0x60)
                        : 0;

        if (fn_1_1DA200() == 1) {
            spC = fn_8005C2D4(var27);
            created = spC;
            var31 = 1;
        } else {
            sp8 = fn_8005C2D4(0);
            created = sp8;
            var24 = 1;
        }
        refAdd(created);
        refRelease(lbl_1_bss_53938);
        lbl_1_bss_53938 = created;
        if (var24 != 0) {
            refRelease(sp8);
        }
        if (var31 != 0) {
            refRelease(spC);
        }
    }
    list = (List*)lbl_1_bss_53938;
    count = list->f8;
    off = 0;
    for (i = 0; i < count; i++) {
        refRelease(list->items[i]);
        off += 4;
    }
    count = list->f8;
    for (i = 0; i < count; i++) {
        list->items[i] = 0;
    }
    list->f8 = 0;
    if (fn_1_1D8044() != -1) {
        void* list1C;
        void* items;

        fn_1_1DA200();
        list1C = *(void**)((char*)arg0 + 0x1C);
        items = *(void**)((char*)list1C + 0x10);
        temp30 = *(void**)((char*)items + fn_1_1D8044() * 4);
        cur = temp30;
        i2 = 0;
        off2 = 0;
        for (;;) {
            if (cur != 0) {
                void* clist = *(void**)((char*)cur + 0x1C);
                s32 cnt = *(s32*)((char*)clist + 8);
                s32 start = *(s32*)((char*)cur + 0x34) +
                            (*(s32*)((char*)cur + 0x2C) +
                             *(s32*)((char*)cur + 0x30));

                fn_1_1DA200();
                idx = start;
                while (idx < cnt) {
                    void* citems = *(void**)((char*)clist + 0x10);
                    fn_8005BE88(lbl_1_bss_53938,
                                *(void**)((char*)citems + idx * 4));
                    idx++;
                }
                if (i2 >= *(s32*)((char*)*(void**)((char*)temp30 + 0x28) + 8)) {
                    return;
                }
            }
            {
                void* children = *(void**)((char*)temp30 + 0x28);
                void* citems = *(void**)((char*)children + 0x10);
                cur = *(void**)((char*)citems + off2);
            }
            fn_1_1DA200();
            i2++;
            off2 += 4;
        }
    }
}
