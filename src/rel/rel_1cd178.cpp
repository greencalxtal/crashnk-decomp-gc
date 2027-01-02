// REL unit .text 0x1CD178..0x1CD31C (from tu_1cd178).
//
// fn_1_1CD178(arg0): memset(lbl_1_data_26880, 0, 0xB4) (45-word table);
//   obj = fn_1_6EE4(*lbl_1_bss_E78, arg0); if obj: if
//   fn_1_1796E8(obj) < 1u (cmplwi, pass-through r3) or
//   fn_1_179734(obj) != 2u: fn_1_179630(obj,-1); slot2C(*obj, obj);
//   return. Else loop i < fn_1_1796E8(obj) (called each iteration):
//   fn_1_179B38(obj,i,0,&sp30,0x28); fn_1_179B38(obj,i,1,&sp8,0x28);
//   inner j<0x2D: if strcmp(sp30, lbl_1_data_26CE8[j])==0:
//   lbl_1_data_26880[j] = fn_1_1CD2D8(sp8); break inner. Then
//   fn_1_179630(obj,-1); slot2C(*obj, obj).
// fn_1_1CD2D8(str): sscanf(str, "%d" (&lbl_1_data_26D9C), &local)==1
//   ? local : 0. (Variadic sscanf: crclr before the call.)
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

typedef unsigned int u32;
typedef signed int s32;

// Placeholder class: slot at vtable +0x2C (v08..v28 are the 9 dummies before it).
struct RealObjVt {
    IG_MWCC_VT_HEADER();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(void* b);
};

extern "C" {
extern void* lbl_1_bss_E78;
extern s32 lbl_1_data_26880[];
extern char* lbl_1_data_26CE8[];
extern char lbl_1_data_26D9C[];
void* memset(void* dst, s32 val, u32 n);
void* fn_1_6EE4(void* a, void* b);
u32 fn_1_1796E8(void* a);
u32 fn_1_179734(void* a);
void fn_1_179630(void* a, s32 b);
void fn_1_179B38(void* a, s32 b, s32 c, void* d, s32 e);
s32 strcmp(const char* a, const char* b);
s32 sscanf(const char* a, const char* b, ...);
s32 fn_1_1CD2D8(char* a);
}

extern "C" void fn_1_1CD178(void* arg0) {
    char sp30[0x28];
    char sp8[0x28];
    void* obj;
    s32 i;

    memset(lbl_1_data_26880, 0, 0xB4);
    obj = fn_1_6EE4(lbl_1_bss_E78, arg0);
    if (obj != 0) {
        if (fn_1_1796E8(obj) < 1 || fn_1_179734(obj) != 2) {
            void* realObj;
            fn_1_179630(obj, -1);
            realObj = *(void**)obj;
            ((RealObjVt*)realObj)->v2C(obj);
            return;
        }
        for (i = 0; i < (s32)fn_1_1796E8(obj); i++) {
            s32 j;
            fn_1_179B38(obj, i, 0, sp30, 0x28);
            fn_1_179B38(obj, i, 1, sp8, 0x28);
            for (j = 0; j < 0x2D; j++) {
                if (strcmp(sp30, lbl_1_data_26CE8[j]) == 0) {
                    lbl_1_data_26880[j] = fn_1_1CD2D8(sp8);
                    break;
                }
            }
        }
        {
            void* realObj;
            fn_1_179630(obj, -1);
            realObj = *(void**)obj;
            ((RealObjVt*)realObj)->v2C(obj);
        }
    }
}

extern "C" s32 fn_1_1CD2D8(char* str) {
    s32 value;

    if (sscanf(str, lbl_1_data_26D9C, &value) == 1) {
        return value;
    }
    return 0;
}
