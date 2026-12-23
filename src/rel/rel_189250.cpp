// REL unit .text 0x189250..0x189364 (fn_1_189250): meta field setup.
// Registers one field from the string table at lbl_1_data_20160 (+0x384),
// looks up the hash of the name at +0x24 in the meta's list at +0x28
// (items at +8, count at +0xC), builds a descriptor through
// fn_8005A4DC(hash, 1) with the lazily built lbl_80233854 value at +0x3C,
// 0 at +0x38 and &lbl_1_bss_4A058 at +0x1C, registers it with fn_800565F4
// and names it from +0x394/+0x398/+0x39C. Same shape as fn_1_1D58DC in
// rel_1d4aec.cpp inside the usual field-registration frame.
//
// EQUIVALENT (fields-init class): GC/2.7 rematerialises the string-table
// base and rotates registers vs retail; same calls, arguments and stores
// (see rel_1db8ec in docs/EQUIVALENT.md).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct List {
    u8 pad0[8];
    u32* items;  // 0x08
    s32 count;   // 0x0C
};

static inline s32 findHash(List* list, u32 hash) {
    s32 n = list->count;
    u32* items = list->items;
    for (s32 i = 0; i < n; i++) {
        if (items[i] == hash) {
            return i;
        }
    }
    return -1;
}

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u32 fn_80056688(void* meta, const char* name);
void* fn_8005A4DC(u32 hash, int flag);
void fn_8005DE90();
void fn_800565F4(void* meta, s32 idx, void* obj, int zero);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_4A050;
extern u8 lbl_1_bss_4A058[];
extern u32 lbl_80233854;
extern char lbl_1_data_20160[];

void fn_1_189250() {
    void* meta = lbl_1_bss_4A050;
    char* base = lbl_1_data_20160;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x384, 1);
    u32 hash = fn_80056688(meta, base + 0x24);
    List* list = *(List**)((char*)meta + 0x28);
    s32 found = findHash(list, hash);
    u8* f = (u8*)fn_8005A4DC(hash, 1);
    if (lbl_80233854 == 0)
        fn_8005DE90();
    *(u32*)(f + 0x3C) = lbl_80233854;
    *(u32*)(f + 0x38) = 0;
    *(void**)(f + 0x1C) = (void*)lbl_1_bss_4A058;
    fn_800565F4(meta, found, f, 0);
    fn_80056738(meta, base + 0x394, base + 0x398, base + 0x39C, idx);
}
}
