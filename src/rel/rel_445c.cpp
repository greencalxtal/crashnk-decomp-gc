// REL unit .text 0x445C..0x44EC (from tu_00432c).
//
// fn_1_445C shuts the memory system at lbl_1_bss_760 down: vtable +0xC on the
// arena at +0x134, a page deallocation of the block at +0x12C sized by the
// rodata table + 0xE78, then vtable +0x7C on the object at +0x128.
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

struct MemSystem {
    u8 pad00[0x128];
    void* field128;     // 0x128
    void* field12C;     // 0x12C
    void* field130;     // 0x130
    void* field134;     // 0x134
};

typedef void (*VFnRet)(void*, void*, int);  // hidden return buffer, this, arg
typedef void (*VFn0)(void*);                // this

extern "C" {
extern MemSystem lbl_1_bss_760;
extern int lbl_1_rodata_20[4];

void fn_80195458(void*, u32);

void fn_1_445C() {
    MemSystem* m = &lbl_1_bss_760;
    void* arena = m->field134;
    (*(VFn0*)(*(u8**)arena + 0xC))(arena);

    int total = 0;
    for (int i = 0; i < 4; i++)
        total += lbl_1_rodata_20[i];
    fn_80195458(m->field12C, (u32)(total + 0xE78));

    void* obj = m->field128;
    u8 ret[0x18];
    (*(VFnRet*)(*(u8**)obj + 0x7C))(ret, obj, 0);
}
} // extern "C"
