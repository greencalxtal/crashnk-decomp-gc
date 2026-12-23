// REL unit .text 0x1809E8..0x180C88: fn_1_1809E8 (672 B), the init hook of
// vvActorAnimation. It fills seven field slots of the class's global object,
// each slot caching a field object from fn_800575B0. Slots 3 and 6 carry flag
// bytes (+0x34 set, and +0x26 cleared on the last one) before the table call.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, arguments and
// memory writes as the retail disassembly; register allocation differs.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

#define FLD(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" {
extern void* lbl_1_bss_49844;
extern u8 lbl_1_data_1E678[];
extern void* lbl_8023EBC8;
extern void* lbl_8023E6B0;
extern void* lbl_80241C20;
extern void* lbl_80232AF8;
extern void* lbl_1_bss_4971C;
extern void* lbl_8023E780;
extern void* lbl_80232B18;
extern u8* lbl_802329D0;
void* fn_800575B0(void* arg);
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
}

// Field slot idx of obj; the cache holds the field object shared by the class.
static void* getSlot(void* obj, s32 idx, void** cache) {
    void* e = fn_80056674(obj, idx);
    if (*cache == 0) *cache = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));
    FLD(e, 0x38) = *cache;
    return e;
}

extern "C" void fn_1_1809E8(void) {
    void* obj = lbl_1_bss_49844;
    u8* d = lbl_1_data_1E678;
    s32 idx = fn_80056B18(obj);
    fn_800566BC(obj, d + 0xa44, 7);
    getSlot(obj, idx + 0, &lbl_8023EBC8);
    getSlot(obj, idx + 1, &lbl_8023E6B0);
    getSlot(obj, idx + 2, &lbl_80241C20);
    void* e3 = getSlot(obj, idx + 3, &lbl_80232AF8);
    *((u8*)e3 + 0x34) = 1;
    getSlot(obj, idx + 4, &lbl_1_bss_4971C);
    getSlot(obj, idx + 5, &lbl_8023E780);
    void* e6 = getSlot(obj, idx + 6, &lbl_80232B18);
    *((u8*)e6 + 0x34) = 1;
    *((u8*)e6 + 0x26) = 0;
    fn_80056738(obj, d + 0xad8, d + 0xaf4, d + 0xb10, (void*)idx);
}
