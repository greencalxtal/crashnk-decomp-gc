// Cut from the unit at 0x2A8BE4: only .text 0x2A9964..0x2A9DB8; the rest of that
// range is owned by other units.
// REL unit .text 0x2A8BE4..0x2A9E20 (carved from auto/tu_2a8be4):
// gate fn_1_2A8BE4; fn_1_2A8C28 slot-8/11/15/7/16/10 walk
// (fabsf/floor/ceil wrap at +0x5C); fn_1_2A9160 dedupe via
// fn_1_23A1C8 appends and fn_1_27B228/fn_1_2632EC merges;
// fn_1_2A9964 pairwise slot-11 bisection (fn_1_270D60).
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
#define NULL 0
static inline f32 fabsf(f32 x) { return __fabsf(x); }

extern f32 lbl_1_rodata_1C088;
extern f32 lbl_1_rodata_1C098;

typedef f32 (*SlotFn_fn_1_2A8C28_1)(void*, void*, f32, f32);
typedef void (*SlotFn_fn_1_2A8C28_2)(void*, void*, void*, f32);
typedef s32 (*SlotFn_fn_1_2A8C28_3)(void*, s32);
typedef void (*SlotFn_fn_1_2A8C28_4)(void*, void*);
typedef void (*SlotFn_fn_1_2A8C28_5)(void*, void*, void*);
typedef void (*SlotFn_fn_1_2A8C28_6)(void*);
typedef void (*SlotFn_fn_1_2A8C28_7)(void*, void*);
typedef void (*SlotFn_fn_1_2A9160_1)(void*, s32, void*);
typedef u8 (*SlotFn_fn_1_2A9964_1)(void*);
typedef f32 (*SlotFn_fn_1_2A9964_2)(void*);
typedef void (*SlotFn_fn_1_2A9964_3)(void*, f32);
typedef s32 (*SlotFn_fn_1_2A9964_4)(void*, f32);
typedef f32 (*SlotFn_fn_1_2A9964_5)(void*);
typedef void (*SlotFn_fn_1_2A9964_6)(void*, f32);
typedef void (*SlotFn_fn_1_2A9964_7)(void*, f32);
typedef void (*SlotFn_fn_1_2A9964_8)(void*, f32);
typedef void (*SlotFn_fn_1_2A9964_9)(void*, f32);
typedef s32 (*SlotFn_fn_1_2A9964_10)(void*, f32);

extern "C" {
void fn_1_2A8BE4(void*arg0, void *arg1);
void fn_1_2A8C28(void *arg0, void *arg1, void *arg2);
void fn_1_2A9160(void *arg0);
void fn_1_2A9964(void *arg0, void *arg1);
void fn_1_236D24(void *p);
void fn_1_23A1C8(void* vec_, s32* pos, u32 n, s32* value);
void fn_1_253D54(void* arg0_, void* begin_, void* end_);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void fn_1_27089C(void* arg0_, void* arg1_);
void fn_1_270D60(void* arg0, void* pair);
s32 fn_1_270E34(void *);
s32 fn_1_270EF8(void *);
s32 fn_1_271294(void *);
void fn_1_2732D8(void* list, s32 count, void* data);
void fn_1_274AA0(void *list, void *end, s32 one, void *rec);
s32 fn_1_278570(s32 *, s32 *);
s32 fn_1_27B228(void *, s32 *, s32 *, s32 *, s32 *);
s32 fn_1_27B24C(void *, void **, void **, u8 *, s32 *);
void * fn_1_27B300(void *);
void* fn_1_27B30C(void* self);
void * fn_1_27B318(void *);
s32 fn_1_288BC0(void **, s32 *);
void fn_1_29408C(void *arg0, u8 arg1);
s32 fn_1_2A9E20(s32 *, s32);
s32 fn_1_2AA8F0();
s32 fn_1_2AB314(void *arg0, void *arg1, s32 *arg2);
void fn_1_38238(void* self, int zero);
void fn_1_38298(void *self, int zero);

unsigned long strlen(const char *str);
double floor(double x);
double ceil(double x);
void fn_1_382F8(void* self);

void fn_1_2A8BE4(void*arg0, void *arg1);
void fn_1_2A8C28(void *arg0, void *arg1, void *arg2);
void fn_1_2A9160(void *arg0);
void fn_1_2A9964(void *arg0, void *arg1) {
    f32 _cspbuf32[24];
    u8 sp9;
    u8 sp8;
    f32 temp_f0;
    f32 temp_f29;
    f32 temp_f30;
    f32 var_f1;
    f32 var_f26;
    f32 var_f26_2;
    f32 var_f27;
    f32 var_f27_2;
    f32 var_f28;
    void **temp_r27;
    void **temp_r28;
    void **temp_r3;
    void **temp_r3_2;
    void **var_r29;

    temp_r28 = *(void ***)((char*)(*(void**)((char*)(arg1) + 0x0)) + 0x18);
    temp_r27 = *(void ***)((char*)(*(void**)((char*)(arg1) + 0x4)) + 0x18);
    temp_f30 = *(f32*)((char*)(temp_r28)  + 0x14);
    temp_f29 = *(f32*)((char*)(temp_r27)  + 0x14);
    if (temp_f30 < temp_f29) {
        var_f28 = temp_f30;
    } else {
        var_f28 = temp_f29;
    }
    if (temp_f30 != temp_f29) {
        if (temp_f30 > temp_f29) {
            var_r29 = temp_r28;
        } else {
            var_r29 = temp_r27;
        }
        ((s32*)_cspbuf32)[5] = 0;
        ((u32*)_cspbuf32)[6] = 0U;
        *( void* *)((char*)_cspbuf32 + 28) = NULL;
        sp9 = 1;
        fn_1_27B24C(*(void**)((char*)(arg0)  + 0x70), temp_r28, temp_r27, &sp9, (s32*)_cspbuf32 + 5);
        if (sp9 == 0) {
            fn_1_38238((s32*)_cspbuf32 + 5, 0);
            return;
        }
        fn_1_382F8((s32*)_cspbuf32 + 5);
        (((SlotFn_fn_1_2A9964_6*)(*(void**)((char*)(var_r29) + 0)))[11])(var_r29, var_f28);
        fn_1_27B24C(*(void**)((char*)(arg0)  + 0x70), temp_r28, temp_r27, &sp9, (s32*)_cspbuf32 + 5);
        if (sp9 == 0) {
            if ((((u32*)_cspbuf32)[6] != 0U) && (*(f32*)((char*)(*( void* *)((char*)_cspbuf32 + 28))  + 0x54) <(((SlotFn_fn_1_2A9964_1*)(*(void**)((char*)(arg0) + 0)))[8])(arg0))) {
                fn_1_38238((s32*)_cspbuf32 + 5, 0);
                return;
            }
            var_f27 = 0.5f * (f32) fabsf(temp_f30 - temp_f29);
            var_f26 = var_f28 + var_f27;
loop_20:
            if (!(var_f27 > 0.0001f)) {
                if (sp9 == 0) {
                    (((SlotFn_fn_1_2A9964_7*)(*(void**)((char*)(var_r29) + 0)))[11])(var_r29, var_f28);
                    fn_1_38238((s32*)_cspbuf32 + 5, 0);
                    return;
                }
                goto block_23;
            }
            (((SlotFn_fn_1_2A9964_8*)(*(void**)((char*)(var_r29) + 0)))[11])(var_r29, var_f26);
            fn_1_27B24C(*(void**)((char*)(arg0)  + 0x70), temp_r28, temp_r27, &sp9, (s32*)_cspbuf32 + 5);
            if (sp9 != 0) {
                var_f27 *= 0.5f;
                var_f26 -= var_f27;
                goto loop_20;
            }
            if ((((u32*)_cspbuf32)[6] != 0U) && (*(f32*)((char*)(*( void* *)((char*)_cspbuf32 + 28))  + 0x54) <(((SlotFn_fn_1_2A9964_2*)(*(void**)((char*)(arg0) + 0)))[8])(arg0))) {
                fn_1_38238((s32*)_cspbuf32 + 5, 0);
                return;
            }
            var_f27 *= 0.5f;
            var_f26 += var_f27;
            goto loop_20;
        }
block_23:
        fn_1_38238((s32*)_cspbuf32 + 5, 0);
        goto block_24;
    }
block_24:
    var_f1 = *(f32*)((char*)(temp_r28)  + 0x14);
    temp_f0 = *(f32*)((char*)(temp_r27)  + 0x14);
    if (var_f1 < temp_f0) {

    } else {
        var_f1 = temp_f0;
    }
    ((s32*)_cspbuf32)[2] = 0;
    var_f26_2 = var_f1 * 0.5f;
    ((u32*)_cspbuf32)[3] = 0U;
    var_f27_2 = var_f26_2;
    *( void* *)((char*)_cspbuf32 + 16) = NULL;
    sp8 = 1;
loop_34:
    if (!(var_f27_2 > 0.0001f)) {
        if ((var_f27_2 <= 0.0001f) && (sp8 != 0)) {
            *( f32 *)((char*)_cspbuf32 + 0) = *(f32*)((char*)(arg1)  + 0x0);
            *( f32 *)((char*)_cspbuf32 + 4) = *(f32*)((char*)(arg1)  + 0x4);
            fn_1_270D60(*(void **)((char *)(*(void **)((char *)arg0 + 0x70)) + 0x14), &*(f32 *)((char *)_cspbuf32 + 0));
            temp_r3 = *(void ***)((char*)(*(void**)((char*)(arg1) + 0x0)) + 0x18);
            (((SlotFn_fn_1_2A9964_9*)(*(void**)((char*)(temp_r3) + 0)))[11])(temp_r3, temp_f30);
            temp_r3_2 = *(void ***)((char*)(*(void**)((char*)(arg1) + 0x4)) + 0x18);
            (((SlotFn_fn_1_2A9964_10*)(*(void**)((char*)(temp_r3_2) + 0)))[11])(temp_r3_2, temp_f29);
        }
        fn_1_38238((s32*)_cspbuf32 + 2, 0);
        return;
    }(((SlotFn_fn_1_2A9964_3*)(*(void**)((char*)(temp_r28) + 0)))[11])(temp_r28, var_f26_2);(((SlotFn_fn_1_2A9964_4*)(*(void**)((char*)(temp_r27) + 0)))[11])(temp_r27, var_f26_2);
    fn_1_27B24C(*(void**)((char*)(arg0)  + 0x70), temp_r28, temp_r27, &sp8, (s32*)_cspbuf32 + 2);
    if (sp8 != 0) {
        var_f27_2 *= 0.5f;
        var_f26_2 -= var_f27_2;
        goto loop_34;
    }
    if ((((u32*)_cspbuf32)[3] != 0U) && (*(f32*)((char*)(*( void* *)((char*)_cspbuf32 + 16))  + 0x54) <(((SlotFn_fn_1_2A9964_5*)(*(void**)((char*)(arg0) + 0)))[8])(arg0))) {
        fn_1_38238((s32*)_cspbuf32 + 2, 0);
        return;
    }
    var_f27_2 *= 0.5f;
    var_f26_2 += var_f27_2;
    goto loop_34;
}

}
