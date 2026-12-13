// REL unit .text 0x1C93F0..0x1C9600 (from tu_1c93f0).
//
// fn_1_1C93F0(void): tmp = fn_1_6EE4(*lbl_1_bss_E78,
//   &lbl_1_data_26498 ("gfx/ui/butanim.igb"), &lbl_1_bss_E78) (three
//   arguments, as in rel_24224); if !tmp return 0. var =
//   fn_8005BF04(tmp, *lbl_802336C4, &lbl_1_data_264AC
//   ("Scene Graph")) -- r3 is tmp pass-through from the 6EE4 return,
//   NOT the global (draft bug); exactly three arguments. If !var or
//   fn_8005A5AC(var, *lbl_802413B0)==0: var=0. sp8=var; addref var.
//   If sp8==0: return 0 (retail's release block there is dead).
//   var2 = *(sp8+0x14); if !var2 or fn_8005A5AC(var2,
//   *lbl_802422C8)==0: var2=0; addref var2; release
//   *lbl_1_bss_4F7C8 if set; *lbl_1_bss_4F7C8 = var2; if !var2:
//   release sp8; return 0. Release sp8; sp8=0; release tmp
//   (unconditional); release sp8 (now null); return 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Var {
    u32 pad0;
    u32 refs;     // 0x04
    char pad8[0xC];
    void* f14;    // 0x14
};

extern "C" {
extern void* lbl_1_bss_E78;
extern void* lbl_802336C4;
extern void* lbl_802413B0;
extern void* lbl_802422C8;
extern void* lbl_1_bss_4F7C8;
extern char lbl_1_data_26498[];
extern char lbl_1_data_264AC[];
void* fn_1_6EE4(void* a, void* b, void* c);
void* fn_8005BF04(void* self, void* field, const char* name);
u8 fn_8005A5AC(void* a, void* b);
void fn_800590E4(void* p);
}

static inline void refAdd(void* p) {
    if (p != 0) {
        ((RefObj*)p)->refs = ((RefObj*)p)->refs + 1;
    }
}

static inline void refRelease(void* p) {
    if (p != 0) {
        RefObj* r = (RefObj*)p;
        r->refs = r->refs - 1;
        if ((r->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" s32 fn_1_1C93F0(void) {
    RefObj* tmp = (RefObj*)fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_26498,
                                     &lbl_1_bss_E78);
    Var* var;
    Var* var2;
    Var* sp8;

    if (tmp == 0) {
        return 0;
    }
    var = (Var*)fn_8005BF04(tmp, lbl_802336C4, lbl_1_data_264AC);
    if (var == 0 || fn_8005A5AC(var, lbl_802413B0) == 0) {
        var = 0;
    }
    sp8 = var;
    refAdd(var);
    if (sp8 == 0) {
        refRelease(sp8);
        return 0;
    }
    var2 = (Var*)sp8->f14;
    if (var2 == 0 || fn_8005A5AC(var2, lbl_802422C8) == 0) {
        var2 = 0;
    }
    refAdd(var2);
    refRelease((RefObj*)lbl_1_bss_4F7C8);
    lbl_1_bss_4F7C8 = var2;
    if (var2 == 0) {
        refRelease(sp8);
        return 0;
    }
    refRelease(sp8);
    sp8 = 0;
    tmp->refs = tmp->refs - 1;
    if ((tmp->refs & 0x7FFFFF) == 0) {
        fn_800590E4(tmp);
    }
    refRelease(sp8);
    return 1;
}
