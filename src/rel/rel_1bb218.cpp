// REL unit .text 0x1BB218..0x1BB494:
//   fn_1_1BB218(arg0, arg1): constructs the list object at arg0 (vtable
//     chain 24B0C/24B18/24B54 at +8, count arg1 at +0, kind 1 at +0xC
//     selecting the fn_1_1B8D58(arg1*0xC) array at +4, zero at +0x10),
//     then a second 0x14-byte list object (24B28/24B34/24B44) with an
//     arg1<<5 array, stored at arg0+0x14. Returns arg0.
//   fn_1_1BB384(arg0): when the word at arg0+0 is 1, replaces the word
//     at arg0+8 with fn_1_1A2A8C(old).
//   fn_1_1BB3CC(arg0, arg1): index of the 0x20-byte name entry in the
//     sub-list at arg0+0x14 (array at +4, count at +0x10) whose name
//     strcmp-matches arg1; -1 when the sub-list is null, arg1 is null
//     or no entry matches.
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
extern char lbl_1_data_24B0C[];
extern char lbl_1_data_24B18[];
extern char lbl_1_data_24B28[];
extern char lbl_1_data_24B34[];
extern char lbl_1_data_24B44[];
extern char lbl_1_data_24B54[];
void* fn_1_1B8D58(s32 size);
void* fn_1_1B8D78(s32 size);
void* fn_1_1B8E40(s32 size);
s32 fn_1_1A2A8C(s32 arg);
int strcmp(const char* a, const char* b);
}

struct ListObj {
    s32 f0;     // 0x00
    void* f4;   // 0x04
    void* f8;   // 0x08
    s32 fC;     // 0x0C
    s32 f10;    // 0x10
};

struct Holder {
    u8 pad0[0x14];
    ListObj* f14;  // 0x14
};

static inline void initList(ListObj* o, s32 n, char* vt1, char* vt2, char* vt3, s32 stride) {
    o->f8 = vt1;
    o->f0 = n;
    o->fC = 1;
    switch (o->fC) {
    case 0: o->f4 = fn_1_1B8D78(n * stride); break;
    case 1: o->f4 = fn_1_1B8D58(n * stride); break;
    case 2: o->f4 = fn_1_1B8E40(n * stride); break;
    }
    o->f8 = vt2;
    o->f10 = 0;
    o->f8 = vt3;
}

extern "C" ListObj* fn_1_1BB218(ListObj* arg0, s32 arg1) {
    initList(arg0, arg1, lbl_1_data_24B0C, lbl_1_data_24B18, lbl_1_data_24B54, 0xC);
    ListObj* sub = (ListObj*)fn_1_1B8D58(0x14);
    if (sub != 0) {
        initList(sub, arg1, lbl_1_data_24B28, lbl_1_data_24B34, lbl_1_data_24B44, 0x20);
    }
    ((Holder*)arg0)->f14 = sub;
    return arg0;
}

extern "C" void fn_1_1BB384(char* arg0) {
    if (*(s32*)arg0 == 1) {
        *(s32*)(arg0 + 8) = fn_1_1A2A8C(*(s32*)(arg0 + 8));
    }
}

extern "C" s32 fn_1_1BB3CC(Holder* arg0, const char* arg1) {
    ListObj* list = arg0->f14;
    if (list == 0) {
        return -1;
    }
    s32 result = -1;
    if (arg1 == 0) {
        return -1;
    }
    for (s32 i = 0; i < list->f10; i++) {
        if (strcmp((char*)list->f4 + i * 0x20, arg1) == 0) {
            result = i;
            break;
        }
    }
    return result;
}
