// main_rel unit .text 0x1D634C-0x1D6508
typedef unsigned char u8;
typedef long s32;
typedef unsigned long u32;

struct Ref1D634C {
    u32 f0;   // 0x00
    u32 refs; // 0x04
};

struct Handle1D634C {
    Ref1D634C* ref;
    s32 f4;
    s32 f8;
    s32 fC;
};

struct Bss53298 {
    char pad0[0x384];
    s32 f384;                  // 0x384
    s32 ids[10];               // 0x388
    char mtx[10][0x40];        // 0x3B0
    s32 f630;                  // 0x630
    s32 f634;                  // 0x634
    s32 f638;                  // 0x638
    s32 f63C;                  // 0x63C
    s32 f640;                  // 0x640
    s32 f644;                  // 0x644
    s32 f648;                  // 0x648
    s32 f64C;                  // 0x64C
    u8 f650;                   // 0x650
    char pad651[0xF];
    Handle1D634C handles[5];   // 0x660
};

struct Data27FC8 {
    char pad0[0xBC];
    s32 fBC; // 0xBC
    s32 fC0; // 0xC0
    u8 fC4;  // 0xC4
    char padC5[3];
    s32 fC8; // 0xC8
};

extern "C" {
extern Bss53298 lbl_1_bss_53298;
extern Data27FC8 lbl_1_data_27FC8;
extern char lbl_802399F0[];
extern void fn_800A6E3C(void* dst, void* src);
extern void fn_800590E4(void* p);
}

static inline void release1D634C(Handle1D634C& h) {
    Ref1D634C* r = h.ref;
    if (r != 0) {
        r->refs--;
        if ((r->refs & 0x7FFFFF) == 0) {
            fn_800590E4(r);
        }
    }
    h.ref = 0;
}

extern "C" void fn_1_1D634C() {
    Bss53298& s = lbl_1_bss_53298;
    Data27FC8& d = lbl_1_data_27FC8;

    s32* ids = s.ids;
    s.f384 = 0;
    for (s32 i = 0; i < 10; i++) {
        ids[i] = -1;
        fn_800A6E3C(s.mtx[i], lbl_802399F0);
    }

    s.f630 = 0;
    d.fBC = -1;
    d.fC0 = -1;
    s.f634 = 0;
    s.f638 = 0;
    s.f63C = 0;
    s.f640 = 0;
    s.f64C = 0;
    s.f648 = 0;
    s.f650 = 0;
    d.fC4 = 1;

    release1D634C(s.handles[0]);
    release1D634C(s.handles[1]);
    release1D634C(s.handles[2]);
    release1D634C(s.handles[3]);
    release1D634C(s.handles[4]);
    s.handles[4].f4 = 0;
    s.handles[4].f8 = 0;
    d.fC8 = -1;
}
