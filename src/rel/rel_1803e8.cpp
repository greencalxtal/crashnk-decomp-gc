// REL unit .text 0x1803E8..0x180818: fn_1_1803E8 (572 B) and fn_1_180624 (500 B).
// fn_1_1803E8 is the init hook of vvAnimationInfo: it fills six field slots of
// the class's global object, each slot caching a field object from fn_800575B0.
// fn_1_180624 is the create hook of vvActorAnimation: it builds a temporary
// 0x24-byte object, reads one word through the global offset at
// lbl_802329D0+0x390, then destroys the object.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, arguments and
// memory writes as the retail disassembly; register allocation differs.
//
// shortcut: fn_1_180624 returns 0 where retail reads the word at the offset
// when the allocation fails, upgrade if the allocator can return null here.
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
extern void* lbl_1_bss_49828;
extern u8 lbl_1_data_1E678[];
extern void* lbl_1_data_1F514[];
extern void* lbl_8023E1C8;
extern void* lbl_802422E8;
extern void* lbl_80233838;
extern void* lbl_802420A0;
extern void* lbl_80233B00;
extern void* lbl_80239948;
extern u8* lbl_802329D0;
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_800590E4(void* p);
void* fn_800575B0(void* arg);
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
}

static void rel(void* p) {
    if (p) {
        u32 n = ((u32*)p)[1] - 1;
        ((u32*)p)[1] = n;
        if ((n & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

// Field slot idx of obj; the cache holds the field object shared by the class.
static void* getSlot(void* obj, s32 idx, void** cache) {
    void* e = fn_80056674(obj, idx);
    if (*cache == 0) *cache = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));
    FLD(e, 0x38) = *cache;
    return e;
}

extern "C" void fn_1_1803E8(void) {
    void* obj = lbl_1_bss_49828;
    u8* d = lbl_1_data_1E678;
    s32 idx = fn_80056B18(obj);
    fn_800566BC(obj, d + 0x964, 6);
    getSlot(obj, idx + 0, &lbl_8023E1C8);
    getSlot(obj, idx + 1, &lbl_802422E8);
    getSlot(obj, idx + 2, &lbl_80233838);
    getSlot(obj, idx + 3, &lbl_802420A0);
    getSlot(obj, idx + 4, &lbl_80233B00);
    getSlot(obj, idx + 5, &lbl_80239948);
    fn_80056738(obj, d + 0x9c8, d + 0x9e0, d + 0x9f8, (void*)idx);
}

extern "C" void* fn_1_180624(void) {
    void* p = __nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (p) {
        __ct__8igObjectFv(p);
        FLD(p, 0x8) = 0;
        FLD(p, 0xc) = 0;
        FLD(p, 0x10) = 0;
        FLD(p, 0x14) = 0;
        FLD(p, 0x18) = 0;
        FLD(p, 0x1c) = 0;
        FLD(p, 0x20) = 0;
        FLD(p, 0) = lbl_1_data_1F514;
    }
    void* r30 = p ? FLD(p, *(s32*)(lbl_802329D0 + 0x390)) : 0;
    if (p) {
        FLD(p, 0) = lbl_1_data_1F514;
        rel(FLD(p, 0x20));
        rel(FLD(p, 0x1c));
        rel(FLD(p, 0x18));
        rel(FLD(p, 0x14));
        rel(FLD(p, 0x10));
        rel(FLD(p, 0xc));
        rel(FLD(p, 0x8));
        __dl__8igObjectFPv(p);
    }
    return r30;
}
