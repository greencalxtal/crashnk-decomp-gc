// REL unit .text 0x3DB0..0x3EF4 (memory system bring-up).
//
// fn_1_3DB0 records a start time. fn_1_3DEC builds the global memory system in
// lbl_1_bss_760: it carves a page-aligned block from the engine heap
// (lbl_80297520/lbl_80297524), creates the allocator arena over it with
// fn_1_136A30 and stores the arena pointer at lbl_1_bss_760+0x134. That slot
// is the 4-byte object dtk carved as lbl_1_bss_894: the global allocator that
// fn_1_8 later uses (bss_760+0x134 == bss_894), which is why nothing writes
// lbl_1_bss_894 by name.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

// The memory-system singleton: dtk carved it as separate .bss objects
// (lbl_1_bss_760 is 0x128 bytes, then lbl_1_bss_888, 894, 898, 89C...), but
// the code indexes one struct at lbl_1_bss_760. +0x128 == bss_888,
// +0x134 == bss_894, +0x12C == bss_88C.
struct MemSystem {
    u8 pad00[0x128];
    void* field128;     // 0x128
    void* field12C;     // 0x12C
    void* field130;     // 0x130
    void* field134;     // 0x134 (lbl_1_bss_894): global allocator arena
};

extern "C" {
extern MemSystem lbl_1_bss_760;
extern u32 lbl_1_bss_898;
extern s32 lbl_1_rodata_20[4];
extern void* lbl_802334E4;
extern void* lbl_80297520;
extern u32 lbl_80297524;
extern void fn_1_1370F0();

u32 fn_1_137050();
u32 fn_1_13706C();
void fn_1_23CA98();
void fn_1_23CE84();
void* fn_80195358(void* base, u32 size);
void* fn_1_136A30(void* init, void* base, u32 size);

void fn_1_3DB0() {
    u32 start = fn_1_137050();
    u32 now = fn_1_13706C();
    lbl_1_bss_898 = start - now;
}

void fn_1_3DEC() {
    fn_1_23CA98();
    fn_1_23CE84();

    // Virtual call on the singleton at lbl_802334E4, vtable +0x7C. The hidden
    // result buffer is the stack slot at r1+8, so the method returns a struct
    // by value: this is `Ret r = obj->v29(0);` in mwcc's ABI.
    void* obj = lbl_802334E4;
    lbl_1_bss_760.field128 = obj;
    u8 result[0x18];
    typedef void (*VFn)(void*, void*, int);
    VFn vfn = *(VFn*)(*(u8**)obj + 0x7C);
    vfn(result, obj, 0);

    s32 total = 0;
    for (s32 i = 0; i < 4; i++) {
        total += lbl_1_rodata_20[i];
    }
    u32 size = total + 0xE78;
    u32 aligned = (size + 0xFFF) & ~0xFFFu;
    void* base = 0;
    if (aligned <= lbl_80297524) {
        if (fn_80195358(lbl_80297520, aligned) != 0) {
            base = lbl_80297520;
            lbl_80297524 -= aligned;
            lbl_80297520 = (u8*)lbl_80297520 + aligned;
        }
    }
    lbl_1_bss_760.field12C = base;
    lbl_1_bss_760.field134 = fn_1_136A30((void*)fn_1_1370F0, base, size);
}

} // extern "C"
