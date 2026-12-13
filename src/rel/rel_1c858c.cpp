// REL unit .text 0x1C858C..0x1C87D8 (from tu_1c858c).
//
// fn_1_1C858C(void): for each table (lbl_1_data_26434 first, then
//   lbl_1_data_2642C), for outer in 0..1 (do-while): p =
//   table[outer]; if p: for j < *(p+0x10) (reloaded): release
//   *(RefObj**)(*(p+4) + j*0x14) unconditionally (refs-- via the
//   loaded pointer, no null check in retail); p2 = table[outer]
//   (reloaded); if p2: *(p2+8) = &lbl_1_data_264E4, then
//   &lbl_1_data_264F4, then &lbl_1_data_26504 (three stores, last
//   wins); if *(p2+4) != 0: switch (*(p2+0xC)) { 0:
//   fn_1_1B8DCC(*(p2+4)); 1: fn_1_1B8E20(*(p2+4)); 2:
//   fn_1_1B8EB8(*(p2+4)); } (r3 pass-through of *(p2+4) in retail);
//   *(p2+4) = 0; *(p2+0) = 0; fn_1_1B8E20(p2); table[outer] = 0.
//   (If p2 reloads as null, retail still calls fn_1_1B8E20(0) and
//   clears the table slot.)
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct P858 {
    void* f0;     // 0x00
    void* f4;     // 0x04
    void* f8;     // 0x08
    s32 fC;       // 0x0C
    s32 f10;      // 0x10
};

extern "C" {
extern P858* lbl_1_data_2642C[];
extern P858* lbl_1_data_26434[];
extern char lbl_1_data_264E4[];
extern char lbl_1_data_264F4[];
extern char lbl_1_data_26504[];
void fn_800590E4(void* p);
void fn_1_1B8DCC(void* a);
void fn_1_1B8E20(void* a);
void fn_1_1B8EB8(void* a);
}

static inline void refReleaseEntry(void* entryWord) {
    RefObj* r = (RefObj*)entryWord;
    r->refs = r->refs - 1;
    if ((r->refs & 0x7FFFFF) == 0) {
        fn_800590E4(entryWord);
    }
}

static inline void teardownTable(P858** table) {
    s32 outer;
    s32 off = 0;

    for (outer = 0; outer < 2; outer++) {
        P858* p = table[outer];
        if (p != 0) {
            s32 j;
            s32 eoff = 0;
            P858* p2;
            for (j = 0; j < *(s32*)((char*)p + 0x10); j++) {
                refReleaseEntry(*(void**)((char*)p->f4 + eoff));
                eoff += 0x14;
            }
            p2 = table[outer];
            if (p2 != 0) {
                p2->f8 = lbl_1_data_264E4;
                p2->f8 = lbl_1_data_264F4;
                p2->f8 = lbl_1_data_26504;
                if (p2->f4 != 0) {
                    switch (p2->fC) {
                    case 0:
                        fn_1_1B8DCC(p2->f4);
                        break;
                    case 1:
                        fn_1_1B8E20(p2->f4);
                        break;
                    case 2:
                        fn_1_1B8EB8(p2->f4);
                        break;
                    }
                    p2->f4 = 0;
                }
                p2->f0 = 0;
            }
            fn_1_1B8E20(p2);
            table[outer] = 0;
        }
        off += 4;
    }
}

extern "C" void fn_1_1C858C(void) {
    teardownTable(lbl_1_data_26434);
    teardownTable(lbl_1_data_2642C);
}
