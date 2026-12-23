// REL unit .text 0x1EE960..0x1EEAB0: filtered append through slot
// 0x74 of the indexed object at +0x14 (index at +0x10, incremented
// after the call), returning 1, or 0 when the filter rejects arg1;
// the two tiny counter resets. Verified against the retail
// disassembly. Type and member names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

struct ArgObj {
    u8 pad00[0x14];
    u32 f14;          // +0x14
    u32 f18;          // +0x18
    u32 f1C;          // +0x1C
    u32 f20;          // +0x20
};

struct SelfE9 {
    u8 pad00[0x10];
    s32 idx;          // +0x10
    void* arr14;      // +0x14 (object array, indexed by idx)
    u8 pad18[0x244 - 0x18];
    s32 f244;         // +0x244
};

struct Vt74 {
    u8 pad000[0x74];
    void (*slot74)(void* self, void* a, void* b, void* c, void* d, float* e, float* f, f32 g, f32 h); // +0x74
};

extern "C" {
void fn_800590E4(void* p);
unsigned char fn_8005A5AC(void* object, void* meta);
extern void* lbl_1_bss_58EC8;
extern float lbl_1_rodata_173F0;
extern float lbl_1_rodata_173F4;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

extern "C" s32 fn_1_1EE960(SelfE9* arg0, Rt* arg1) {
    Rt* node = 0;
    if (arg1 && fn_8005A5AC(arg1, lbl_1_bss_58EC8) != 0)
        node = arg1;
    Rt* sp8 = node;
    if (sp8)
        sp8->rc = sp8->rc + 1;
    if (sp8) {
        ArgObj* aobj = (ArgObj*)sp8;
        void* target = *(void**)((char*)arg0 + arg0->idx * 4 + 0x14);
        ((Vt74*)*(void***)target)->slot74(target, (void*)aobj->f1C, (void*)aobj->f20, (void*)aobj->f14, (void*)aobj->f18, &lbl_1_rodata_173F4, &lbl_1_rodata_173F0, lbl_1_rodata_173F0, lbl_1_rodata_173F4);
        arg0->idx = arg0->idx + 1;
        releaseRef(sp8);
        return 1;
    }
    return 0;
}

extern "C" void fn_1_1EEA90(SelfE9* arg0) {
    arg0->idx = 0;
    arg0->f244 = 0;
}

extern "C" void fn_1_1EEAA0(SelfE9* arg0) {
    arg0->idx = 0;
    arg0->f244 = 0;
}
