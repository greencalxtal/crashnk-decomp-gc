// REL unit .text 0x1E03A8..0x1E04D4: lazily registers the class meta at
// lbl_1_bss_55104, runs fn_801361BC over it with the fn_1_1E0314 probe, then
// installs fn_800924F0's result into lbl_1_bss_551A4 (releasing the previous
// handle) and calls its virtual slot 0x74 with 1. The two counted locals
// follow the refcount idiom (decrement, fn_800590E4 at zero low bits).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" void fn_800590E4(void* p);

struct Rt {
    void** vt;
    u32 rc;
    void release() {
        rc = rc - 1;
        if ((rc & 0x7FFFFF) == 0) fn_800590E4(this);
    }
};

struct Vt {
    u8 pad00[0x74];
    void (*slot74)(Rt* self, int arg);  // 0x74
};

extern "C" {
Rt* fn_8004E1C0();
Rt* fn_80100948();
void fn_1_1DE890();
void fn_801361BC(void* a, void* meta, void* probe, void** slot);
Rt* fn_800924F0(Rt* p);
void fn_1_1E0314();
extern Rt* lbl_1_bss_55104;
extern Rt* lbl_1_bss_551A4;
}

extern "C" void fn_1_1E03A8() {
    Rt* a = fn_8004E1C0();
    Rt* t = fn_80100948();
    if (lbl_1_bss_55104 == 0 || (((u32*)lbl_1_bss_55104)[9] & 4) == 0) {
        fn_1_1DE890();
    }
    fn_801361BC(t, lbl_1_bss_55104, (void*)fn_1_1E0314, (void**)&lbl_1_bss_55104);
    if (a != 0) {
        a->rc = a->rc - 1;
        if ((a->rc & 0x7FFFFF) == 0) fn_800590E4(a);
    }
    a = 0;
    Rt* b = fn_8004E1C0();
    if (lbl_1_bss_551A4 != 0) {
        lbl_1_bss_551A4->rc = lbl_1_bss_551A4->rc - 1;
        if ((lbl_1_bss_551A4->rc & 0x7FFFFF) == 0) fn_800590E4(lbl_1_bss_551A4);
    }
    Rt* obj = fn_800924F0(b);
    lbl_1_bss_551A4 = obj;
    ((Vt*)obj->vt)->slot74(obj, 1);
    if (a != 0) {
        a->rc = a->rc - 1;
        if ((a->rc & 0x7FFFFF) == 0) fn_800590E4(a);
    }
}
