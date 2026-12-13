// REL units .text 0x17BD40..0x17BF20:
//   fn_1_17BD40 meta field setup: registers three fields from the string
//     table at lbl_1_data_1E678 (+0x40), stores the lazily built pooled
//     values at +0x38 and 1 at +0x34 of fields n and n+1, and names them
//     from +0x88/+0x94/+0xA0 (fields-init shape, cf. rel_1db8ec).
//   fn_1_17BE60 instantiate: allocates a 0xC8-byte object, constructs it,
//     installs the vtable chain lbl_1_data_1FDB8 -> lbl_8021D328 ->
//     lbl_8021D440 -> lbl_1_data_1FFBC in steps, zeroes the word fields at
//     +8..+0x14, +0x38..+0x44 and +0x60, constructs the sub-object at +0x70
//     through fn_800A66FC, reads one word at the meta-driven offset from
//     the context at lbl_802329D0+0x390, then destroys the object through
//     fn_1_17BF20(obj, 1, lbl_802329D0) and returns the read word.
//
// EQUIVALENT (fields-init class for fn_1_17BD40): GC/2.7 rematerialises
// the string-table base vs retail; same calls, arguments and stores.
// fn_1_17BE60 is written in the manual instantiate style of rel_1871d0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_496F0;
extern u32 lbl_1_bss_49710;
extern Glob* lbl_802329D0;
extern u32 lbl_80239940;
extern char lbl_1_data_1E678[];

void fn_1_17BD40() {
    void* meta = lbl_1_bss_496F0;
    char* base = lbl_1_data_1E678;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x40, 3);
    u8* field = fn_80056674(meta, idx);
    if (lbl_1_bss_49710 == 0)
        lbl_1_bss_49710 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(field + 0x38) = lbl_1_bss_49710;
    *(u8*)(field + 0x34) = 1;
    u8* field1 = fn_80056674(meta, idx + 1);
    if (lbl_80239940 == 0)
        lbl_80239940 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(field1 + 0x38) = lbl_80239940;
    *(u8*)(field1 + 0x34) = 1;
    fn_80056738(meta, base + 0x88, base + 0x94, base + 0xA0, idx);
}
}

struct Obj {
    void** vt;                    // 0x00
    u32 pad04;                    // 0x04
    u32 f08;                      // 0x08
    u32 f0C;                      // 0x0C
    u32 f10;                      // 0x10
    u32 f14;                      // 0x14
    u8 pad18[0x38 - 0x18];
    u32 f38;                      // 0x38
    u32 f3C;                      // 0x3C
    u32 f40;                      // 0x40
    u32 f44;                      // 0x44
    u8 pad48[0x60 - 0x48];
    u32 f60;                      // 0x60
    u8 pad64[0x70 - 0x64];
    u8 sub70[0xC8 - 0x70];        // 0x70
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void fn_800A66FC(void* sub, void* table, int zero);
void fn_1_17BF20(void* obj, int flag, void* ctx);
extern void* lbl_1_data_1FDB8[];
extern void* lbl_8021D328[];
extern void* lbl_8021D440[];
extern void* lbl_1_data_1FFBC[];

void* fn_1_17BE60() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0xC8, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_1_data_1FDB8;
        obj->vt = lbl_8021D328;
        obj->f08 = 0;
        obj->f0C = 0;
        obj->f10 = 0;
        obj->f14 = 0;
        obj->vt = lbl_8021D440;
        obj->f38 = 0;
        obj->f3C = 0;
        obj->f40 = 0;
        obj->f44 = 0;
        obj->f60 = 0;
        obj->vt = lbl_1_data_1FFBC;
        fn_800A66FC(obj->sub70, lbl_8021D440, 0);
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_17BF20(obj, 1, (void*)lbl_802329D0);
    return result;
}
}
