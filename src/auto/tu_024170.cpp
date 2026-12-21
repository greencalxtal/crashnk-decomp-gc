// REL unit .text 0x24170..0x24224 (inside auto/tu_024170): static initializer
// of the global object at lbl_1_bss_76C0. It stores the three float limits
// (epsilon, max, min) at +0x1C0, +0x1C4 and +0x1C8, builds the 4-element
// array at +0x4D0 (fn_80007024 with the element ctor fn_1_23C08, the element
// dtor fn_1_23C28, size 0x20 and count 4), registers the array destructor
// fn_1_24224 with __register_global_object (object 0, registration node at
// +0x4C4), then copies two words inside lbl_1_data_3170: +0x154 -> +0xD4 and
// +0x15C -> +0xD8.
//
// Retail argument trace for fn_80007024: r3 = self+0x4D0, r4 = fn_1_23C08,
// r5 = fn_1_23C28, r6 = 0x20, r7 = 4. Two more values are live into the call
// and are passed as the sixth integer argument and as floats 1 and 2:
// r8 holds the high half of lbl_1_bss_76C0 (lis r8,lbl@ha, reused by the
// addi of the object address) and f1/f2 hold __float_max and
// __float_epsilon, loaded for the stores above. The helper is the same
// construct-array routine that rel_e2dcc.cpp calls with five arguments, so
// the extra values are passed here only to reproduce the retail register
// state.
//
// Equivalent, not byte-matching: GC/2.7 does not keep the object and data
// bases in r31 and r30 across the call (retail saves both), and it rebuilds
// the sixth argument as an addis/rlwinm pair where retail uses one lis of the
// object's high half. The register state seen by fn_80007024 and by the
// registration call is the same value for every argument.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

extern "C" {

extern float __float_min;
extern float __float_max;
extern float __float_epsilon;
extern char lbl_1_bss_76C0[];
extern char lbl_1_data_3170[];

void fn_1_23C08();
void fn_1_23C28();
void fn_1_24224();
void fn_80007024(void* dst, void* ctor, void* dtor, int size, int count,
                 u32 hi, float fmax, float feps);
void __register_global_object(void* object, void* dtor, void* regmem);
void fn_1_24170();

}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_24170;
#pragma force_active off

extern "C" void fn_1_24170() {
    char* self = lbl_1_bss_76C0;
    char* data = lbl_1_data_3170;
    *(float*)(self + 0x1C0) = __float_epsilon;
    *(float*)(self + 0x1C4) = __float_max;
    *(float*)(self + 0x1C8) = __float_min;

    fn_80007024(self + 0x4D0, (void*)fn_1_23C08, (void*)fn_1_23C28, 0x20, 4,
                ((u32)lbl_1_bss_76C0 + 0x8000) & 0xFFFF0000, __float_max, __float_epsilon);
    __register_global_object(0, (void*)fn_1_24224, self + 0x4C4);

    *(u32*)(data + 0xD4) = *(u32*)(data + 0x154);
    *(u32*)(data + 0xD8) = *(u32*)(data + 0x15C);
}
