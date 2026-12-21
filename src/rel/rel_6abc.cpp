// REL unit .text 0x6ABC..0x6BDC (carved from auto/tu_006abc).
//
// Boot step: looks up the named object at key +0xBF4 in the pool at self+4
// and, if it exists, pumps the boot manager until 13CBFC reports the step is
// done (fn_1_86EC with state 1 on the first pass, 2 on later passes), then
// leaves the loading state (state 3) when it was entered, hands the object
// its 0xB4 slot argument +0xBE8, enables it (fn_1_13E134 flag 1) and releases
// the key from the pool (fn_1_13B6EC flag 0).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_006abc.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

// Object whose vptr sits at +4: a class with a non-polymorphic base.
#define V(n) virtual void v##n();
struct Base0 {
    u32 field;
};
struct VObj2 : Base0 {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39)
    V(40) V(41) V(42)
    virtual void target(void* arg);  // 0xB4
};
#undef V

extern "C" {
extern char lbl_1_data_D58[];

void* fn_1_13B5B4(void* pool, void* key);
void fn_1_13B6EC(void* pool, int flag, void* key);
void fn_1_13E134(void* obj, int flag);
u8 fn_1_13CBFC(void* obj, void* a, void* b, int c, int d, void* e, void* f);
void fn_1_86EC(int a, int b, int c, int d);

void fn_1_6ABC(char* self) {
    char* base = lbl_1_data_D58;
    VObj2* obj = (VObj2*)fn_1_13B5B4(*(void**)(self + 4), base + 0xBF4);
    if (obj == 0)
        return;

    u8 done = 0;
    u8 stepped = 0;
    while (done == 0) {
        void* p = fn_1_13B5B4(*(void**)(self + 4), base + 0xBCC);
        void* q = fn_1_13B5B4(*(void**)(self + 4), base + 0xBD8);
        done = fn_1_13CBFC(obj, base + 0xBF8, q, 0, 0, base + 0xC00, p);
        if (done == 0) {
            int state = 1;
            if (stepped)
                state = 2;
            fn_1_86EC(1, state, 0, 0);
            stepped = 1;
        }
    }
    if (stepped)
        fn_1_86EC(1, 3, 0, 0);

    obj->target(base + 0xBE8);
    fn_1_13E134(obj, 1);
    fn_1_13B6EC(*(void**)(self + 4), 0, base + 0xBF4);
}
}
