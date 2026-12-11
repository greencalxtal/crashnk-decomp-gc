// REL unit .text 0x246CC..0x247BC (tu_024688).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): one update chain.
// When the global mode word is not 3, run the six-step transform on the
// object; otherwise latch the cached float. Every call's arguments are as
// the retail code sets them (r6 is stale for the first call, which takes
// three).

typedef unsigned int u32;
typedef signed int s32;

extern void* lbl_1_bss_28B0;
extern float lbl_1_rodata_140B8;
extern "C" void* fn_1_24E88(void*, void*, void*);
extern "C" void fn_1_247FC(void*, void*);
extern "C" void fn_1_24958(void*, void*, void*, void*);
extern "C" void fn_1_24FC8(void*, void*, void*, void*);
extern "C" void fn_1_24B24(void*, void*, void*);
extern "C" void fn_1_24824(void*, void*);
extern "C" void fn_1_24CD8(void*, void*, void*);
extern "C" void fn_1_247BC(void*, void*);
extern "C" void fn_1_243A0(void*, void*, float);

extern "C" void fn_1_246CC(void* self, void* a, void* b, void* c) {
    if (*(s32*)((char*)lbl_1_bss_28B0 + 0x60) != 3) {
        void* r31 = fn_1_24E88(self, a, c);
        fn_1_247FC(self, b);
        fn_1_24958(self, a, b, r31);
        fn_1_24FC8(self, a, b, r31);
        fn_1_24B24(self, a, b);
        fn_1_24824(self, a);
        fn_1_24CD8(self, a, b);
        fn_1_247BC(self, c);
    } else {
        *(float*)((char*)self + 0x9C) = lbl_1_rodata_140B8;
    }
    fn_1_243A0((char*)self + 0x1C, c, *(float*)((char*)self + 0x9C));
}
