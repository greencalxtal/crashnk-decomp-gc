// REL unit .text 0x17FF4C..0x180208: fn_1_17FF4C (140 B) and fn_1_17FFD8 (560 B).
// fn_1_17FF4C is the init hook of the combiner meta object: it registers the
// field table of the class's global object. fn_1_17FFD8 is the create hook of
// the same class; it builds a temporary 0x2C-byte object, reads one word
// through the global offset at lbl_802329D0+0x390, then destroys the object.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, arguments and
// memory writes as the retail disassembly; register allocation and the
// inlined vtable/ctor stores differ. The final vtable value is the only one
// observable after the constructor, so the intermediate stores are dropped.
//
// shortcut: fn_1_17FFD8 returns 0 where retail reads the word at the offset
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
extern void* lbl_1_bss_49820;
extern u8 lbl_1_data_1E678[];
extern void* lbl_1_data_1E2F8[];
extern void* lbl_1_data_1F564[];
extern void* lbl_801F7788[];
extern u8* lbl_802329D0;
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* chunk);
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_8001F2FC(void* field, s32 value);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
}

// Handle with its refcount at +4; the release drops it and frees at zero.
static void rel(void* p) {
    if (p) {
        u32 n = ((u32*)p)[1] - 1;
        ((u32*)p)[1] = n;
        if ((n & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

extern "C" void fn_1_17FF4C(void) {
    void* obj = lbl_1_bss_49820;
    u8* d = lbl_1_data_1E678;
    s32 idx = fn_80056B18(obj);
    fn_800566BC(obj, d + 0x914, 1);
    fn_8001F2FC(fn_80056674(obj, idx), 1);
    fn_80056738(obj, d + 0x92c, d + 0x930, d + 0x934, (void*)idx);
}

extern "C" void* fn_1_17FFD8(void) {
    void* p = __nw__8igObjectFUlP12igMemoryPool(0x2c, 0);
    if (p) {
        __ct__8igObjectFv(p);
        FLD(p, 0x8) = 0;
        FLD(p, 0x14) = 0;
        FLD(p, 0x18) = 0;
        FLD(p, 0x1c) = 0;
        FLD(p, 0x20) = 0;
        FLD(p, 0x24) = 0;
        FLD(p, 0x28) = 0;
        FLD(p, 0) = lbl_1_data_1F564;
    }
    void* r30 = p ? FLD(p, *(s32*)(lbl_802329D0 + 0x390)) : 0;
    if (p) {
        FLD(p, 0) = lbl_1_data_1F564;
        rel(FLD(p, 0x28));
        rel(FLD(p, 0x24));
        rel(FLD(p, 0x20));
        rel(FLD(p, 0x1c));
        rel(FLD(p, 0x18));
        rel(FLD(p, 0x14));
        FLD(p, 0) = lbl_801F7788;
        FLD(p, 0) = lbl_1_data_1E2F8;
        u8* f8 = (u8*)FLD(p, 0x8);
        if (f8) {
            // Array header: the count sits at -4, the allocation base at -8.
            u32 n = ((u32*)f8)[-1] - 1;
            ((u32*)f8)[-1] = n;
            if (n == 0) fn_8006BD54(((void**)f8)[-2], f8 - 8);
        }
        __dl__8igObjectFPv(p);
    }
    return r30;
}
