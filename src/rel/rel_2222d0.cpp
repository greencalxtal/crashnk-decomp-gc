// REL unit .text 0x2222D0..0x222444: meta field setup with a hash
// lookup. Registers two fields from lbl_1_data_31EB0 (+0x300), finds
// the index of fn_80056688(meta, base+0x60) in the meta list at +0x28
// (items +8, count +0xC), builds a descriptor via fn_8005A4DC(hash, 1)
// configured with fn_80045A94(descriptor, 0x12C) and &lbl_1_bss_5F0A8
// at +0x1C, registers it via fn_800565F4, names it, then registers
// the two fields (+0x38 lazy pooled value, +0x40=4, +0x26=0 on the
// first; +0x34=4, +0x26=0 on the second).
// EQUIVALENT (fields-init class): GC/2.7 rematerialises the base.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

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
void fn_80045A94(void* field, s32 value);
void fn_800565F4(void* meta, s32 idx, void* obj);
u8* fn_80056674(void* meta, s32 idx);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void fn_80056B24(void* callback);
void fn_1_222464();
extern void* lbl_1_bss_5F0A4;
extern u8 lbl_1_bss_5F0A8[];
extern u32 lbl_1_bss_60ADC;
extern Glob* lbl_802329D0;
extern char lbl_1_data_31EB0[];

void fn_1_2222D0() {
    void* meta = lbl_1_bss_5F0A4;
    char* base = lbl_1_data_31EB0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x300, 2);
    u32 hash = fn_80056688(meta, base + 0x60);
    List* list = *(List**)((char*)meta + 0x28);
    s32 found = findHash(list, hash);
    u8* desc = (u8*)fn_8005A4DC(hash, 1);
    fn_80045A94(desc, 0x12C);
    *(void**)(desc + 0x1C) = (void*)lbl_1_bss_5F0A8;
    fn_800565F4(meta, found, desc);
    u8* f0 = fn_80056674(meta, idx);
    if (lbl_1_bss_60ADC == 0)
        lbl_1_bss_60ADC = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f0 + 0x38) = lbl_1_bss_60ADC;
    *(u32*)(f0 + 0x40) = 4;
    *(u8*)(f0 + 0x26) = 0;
    u8* f1 = fn_80056674(meta, idx + 1);
    *(u32*)(f1 + 0x34) = 4;
    *(u8*)(f1 + 0x26) = 0;
    fn_80056738(meta, base + 0x324, base + 0x32C, base + 0x334, idx);
    fn_80056B24((void*)fn_1_222464);
}
}
