// REL unit .text 0x181344-0x181498 (Level data and scene object classes).
// vvActor_getMetaObject lazily sets two init flags in the static block
// lbl_1_bss_492A8, calls fn_80057240 with the group meta object and the
// fn_1_180EE8 / fn_1_1814EC factories, then hands the result to *out with
// the retail addref/release order.
//
// EQUIVALENT, not matching: same calls, argument values, offsets and branch
// structure as build/GCNE7D/main_rel/asm/auto/tu_181344.s; register allocation differs.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define W(p, o) (*(s32*)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
extern char lbl_1_bss_492A8;
extern char lbl_1_data_1F1B8;
extern char lbl_1_data_1F1E4;
extern char igGroup_getMetaObject;
extern char fn_1_E9364;
extern char fn_1_181498;
extern char fn_1_1814EC;
extern char fn_1_180EE8;

void fn_80057240(void* out, s32 a1, void* a2, void* a3, void* a4, void* a5, void* a6, s32 a7,
                 void* a8, s32 a9, void* a10, s32 a11, void* a12);
void fn_800590E4(void* p);

static void addref(void* p) {
    if (p) W(p, 4) += 1;
}

static void rc_release(void* p) {
    if (p == 0) return;
    W(p, 4) -= 1;
    if ((W(p, 4) & 0x7FFFFF) == 0) fn_800590E4(p);
}

void vvActor_getMetaObject(void** out) {
    u8* g = (u8*)&lbl_1_bss_492A8;
    if ((s8)B(g, 0x436) == 0) {
        B(g, 0x435) = 0;
        B(g, 0x436) = 1;
    }
    if (B(g, 0x435) == 0) B(g, 0x435) = 1;

    void* res = 0;
    fn_80057240(&res, 0, g + 0x5C0, (void*)&igGroup_getMetaObject, (void*)&fn_1_E9364,
                (void*)&fn_1_181498, (void*)&lbl_1_data_1F1E4, 0x64, (void*)&fn_1_180EE8, 0,
                (void*)&fn_1_1814EC, 0, (void*)&lbl_1_data_1F1B8);

    void* t24 = res;
    addref(res);
    rc_release(res);
    *out = t24;
    addref(*out);
    rc_release(t24);
}
}
