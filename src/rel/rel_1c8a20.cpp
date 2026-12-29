// REL unit .text 0x1C8A20..0x1C912C (from tu_1c8a20).
//
// fn_1_1C8A20(void): r31 = &lbl_1_bss_4F1B8 and r30 =
//   &lbl_1_data_26370 are kept across all four blocks. Each block
//   (name offsets +0xE8/+0xF8/+0x108/+0x118 in 26370, dest fields
//   +0x5F4/+0x5F8/+0x5FC/+0x600 in 4F1B8, buffers sp68/sp48/sp28/sp8
//   of 0x20 bytes): var = 0; obj = fn_1_6EE4(*lbl_1_bss_E78,
//   &26370+off) (two arguments; r5 at retail is the leftover
//   26370@ha lis); if obj: count = fn_1_1796E8(obj) (pass-through
//   r3); if fn_1_179734(obj) > 0: cnt0 = number of i<count with
//   fn_1_179E94(obj,i,0)==0; if cnt0 > 0: var =
//   fn_1_1B8D78(0x14); if var: *(var+8) = &24B28; *(var+0) = cnt0;
//   *(var+0xC) = 0; switch (*(var+0xC)) { 0: *(var+4) =
//   fn_1_1B8D78(cnt0<<5); 1: fn_1_1B8D58(...); 2: fn_1_1B8E40(...); }
//   *(var+8) = &24B34; *(var+0x10) = 0; *(var+8) = &24B44. Then for
//   i<count: if fn_1_179E94(obj,i,0)==0 &&
//   fn_1_17A090(obj,i,0)!=0: fn_1_179B38(obj,i,0,buf,0x20); slot
//   C via *(var+8) table (lwz r12,8(var); lwz r12,0xC(r12)) with
//   (var, buf). fn_1_179630(obj,-1); slot2C(*obj, obj) (vtable).
//   *(4F1B8+dest) = var.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Var {
    s32 f0;    // 0x00
    void* f4;  // 0x04
    void* f8;  // 0x08
    s32 fC;    // 0x0C
    s32 f10;   // 0x10
};

extern "C" {
extern void* lbl_1_bss_E78;
extern char lbl_1_data_26370[];
extern char lbl_1_bss_4F1B8[];
extern char lbl_1_data_24B28[];
extern char lbl_1_data_24B34[];
extern char lbl_1_data_24B44[];
void* fn_1_6EE4(void* a, void* b);
s32 fn_1_1796E8(void* a);
s32 fn_1_179734(void* a);
u8 fn_1_179E94(void* a, s32 b, s32 c);
u8 fn_1_17A090(void* a, s32 b, s32 c);
void fn_1_179B38(void* a, s32 b, s32 c, void* d, s32 e);
void fn_1_179630(void* a, s32 b);
void* fn_1_1B8D78(s32 size);
void* fn_1_1B8D58(s32 size);
void* fn_1_1B8E40(s32 size);
}

#ifdef PORT
#include <stdio.h>
#include <stdlib.h>
#endif

static inline Var* block8A20(char* namePtr, void* buf) {
    Var* var = 0;
    void* obj = fn_1_6EE4(lbl_1_bss_E78, namePtr);

#ifdef PORT
    if (getenv("PORT_CSV_LOG"))
        fprintf(stderr, "csvlog: block %s obj %p rows %d width %d\n", namePtr, obj,
                obj ? (int)fn_1_1796E8(obj) : -1, obj ? (int)fn_1_179734(obj) : -1);
#endif
    if (obj != 0) {
        s32 count = fn_1_1796E8(obj);
        if (fn_1_179734(obj) > 0) {
            s32 cnt0 = 0;
            s32 i;

            for (i = 0; i < count; i++) {
                if (fn_1_179E94(obj, i, 0) == 0) {
                    cnt0++;
                }
            }
            if (cnt0 > 0) {
                var = (Var*)fn_1_1B8D78(0x14);
                if (var != 0) {
                    var->f8 = lbl_1_data_24B28;
                    var->f0 = cnt0;
                    var->fC = 0;
                    switch (var->fC) {
                    case 0:
                        var->f4 = fn_1_1B8D78(cnt0 << 5);
                        break;
                    case 1:
                        var->f4 = fn_1_1B8D58(cnt0 << 5);
                        break;
                    case 2:
                        var->f4 = fn_1_1B8E40(cnt0 << 5);
                        break;
                    }
                    var->f8 = lbl_1_data_24B34;
                    var->f10 = 0;
                    var->f8 = lbl_1_data_24B44;
                }
            }
            for (i = 0; i < count; i++) {
                if (fn_1_179E94(obj, i, 0) == 0 &&
                    fn_1_17A090(obj, i, 0) != 0) {
                    void** vt;

                    fn_1_179B38(obj, i, 0, buf, 0x20);
#ifdef PORT
                    if (getenv("PORT_CSV_LOG"))
                        fprintf(stderr, "csvlog:   row %d of %d: %s (f10 %d)\n", (int)i, (int)count, (char*)buf,
                                (int)var->f10);
#endif
                    vt = (void**)var->f8;
                    ((void (*)(void*, void*))vt[0xC / 4])(var, buf);
                }
#ifdef PORT
                else if (getenv("PORT_CSV_LOG"))
                    fprintf(stderr, "csvlog:   row %d of %d skipped (e0 %d t5 %d)\n", (int)i, (int)count,
                            (int)fn_1_179E94(obj, i, 0), (int)fn_1_17A090(obj, i, 0));
#endif
            }
        }
        fn_1_179630(obj, -1);
        {
            void* realObj = *(void**)obj;
            void** vt = *(void***)realObj;
            ((void (*)(void*, void*))vt[0x2C / 4])(realObj, obj);
        }
    }
    return var;
}

extern "C" void fn_1_1C8A20(void) {
    char* g4F1B8 = lbl_1_bss_4F1B8;
    char* base26370 = lbl_1_data_26370;
    char sp68[0x20];
    char sp48[0x20];
    char sp28[0x20];
    char sp8[0x20];

    *(Var**)(g4F1B8 + 0x5F4) = block8A20(base26370 + 0xE8, sp68);
    *(Var**)(g4F1B8 + 0x5F8) = block8A20(base26370 + 0xF8, sp48);
    *(Var**)(g4F1B8 + 0x5FC) = block8A20(base26370 + 0x108, sp28);
    *(Var**)(g4F1B8 + 0x600) = block8A20(base26370 + 0x118, sp8);
}
