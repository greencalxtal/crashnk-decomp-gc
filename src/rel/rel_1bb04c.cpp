// REL unit .text 0x1BB04C..0x1BB1E8:
//   fn_1_1BB04C(): clears the word at lbl_1_bss_4DB10+0x4E4, releases
//     the object at +0x4E0 through fn_1_1B8E20 and clears it, then
//     releases the sub-object at +0x4DC (vtable chain at its +8, owned
//     +4 object by kind at +0x0C) and clears it.
//   fn_1_1BB134(arg0): when the top bit of arg0 is clear, picks
//     "introdct.dct" (lbl_1_data_254D4) when the mode at
//     lbl_1_bss_28B0+0x60 is 10 or 11, else "ldict.dct"
//     (lbl_1_data_254C8), and returns fn_1_9F40(name, arg0, name).
//     Otherwise returns lbl_1_bss_4DFF0 + entry[arg0 & 0x7FFFFFFF]
//     from the table at lbl_1_bss_4DFEC (entries at +4, count at
//     +0x10; null entry when out of range).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
extern char lbl_1_data_254C8[];
extern char lbl_1_data_254D4[];
extern char lbl_1_data_254E4[];
extern char lbl_1_data_254F4[];
extern u8 lbl_1_bss_4DB10[];
void fn_1_1B8DCC(void* a);
void fn_1_1B8E20(void* a);
void fn_1_1B8EB8(void* a);
s32 fn_1_9F40(char* name, u32 arg, char* name2);
extern void* lbl_1_bss_28B0;
extern s32 lbl_1_bss_4DFF0;
}

struct Table {
    u32 pad0;
    s32* array;  // 0x04
    u8 pad8[8];
    s32 count;   // 0x10
};

extern "C" {
extern Table* lbl_1_bss_4DFEC;
}

static inline void releaseSub(char* p) {
    *(void**)(p + 8) = lbl_1_data_254E4;
    *(void**)(p + 8) = lbl_1_data_254F4;
    void* q = *(void**)(p + 4);
    if (q != 0) {
        switch (*(int*)(p + 0xC)) {
        case 0: fn_1_1B8DCC(q); break;
        case 1: fn_1_1B8E20(q); break;
        case 2: fn_1_1B8EB8(q); break;
        }
        *(int*)(p + 4) = 0;
    }
    *(int*)(p + 0) = 0;
}

extern "C" void fn_1_1BB04C() {
    u8* g = lbl_1_bss_4DB10;
    *(s32*)(g + 0x4E4) = 0;
    void* v = *(void**)(g + 0x4E0);
    if (v != 0) {
        fn_1_1B8E20(v);
        *(s32*)(g + 0x4E0) = 0;
    }
    char* p = *(char**)(g + 0x4DC);
    if (p != 0) {
        releaseSub(p);
        fn_1_1B8E20(p);
        *(void**)(g + 0x4DC) = 0;
    }
}

extern "C" s32 fn_1_1BB134(u32 arg0) {
    if ((arg0 >> 31) == 0) {
        s32 mode = *(s32*)((char*)lbl_1_bss_28B0 + 0x60);
        if ((mode != 0xA) && (mode != 0xB)) {
            return fn_1_9F40(lbl_1_data_254C8, arg0, lbl_1_data_254C8);
        }
        return fn_1_9F40(lbl_1_data_254D4, arg0, lbl_1_data_254D4);
    }
    s32 idx = arg0 & 0x7FFFFFFF;
    Table* table = lbl_1_bss_4DFEC;
    s32* slot;
    if ((idx >= 0) && (idx < table->count)) {
        slot = &table->array[idx];
    } else {
        slot = 0;
    }
    return lbl_1_bss_4DFF0 + *slot;
}
