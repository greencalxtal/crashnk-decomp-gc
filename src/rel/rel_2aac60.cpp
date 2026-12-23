// Only .text 0x2AAC60..0x2AACD0; the neighbours live in other units.
// REL unit .text 0x2AAA98..0x2AAAF54 (carved from auto/tu_2aaa98):
// fn_1_2AAA98 wrap loop (fn_1_2AA8D8/8E0, fn_1_264330/
// fn_1_265CB8, fabsf/floor/ceil, slot-12); fn_1_2AAC60
// fn_1_27B30C probe; fn_1_2AACD0 slot-8 + fn_1_2A52FC;
// fn_1_2AAD44 setter; fn_1_2AADA4 kind factory (allocs +
// fn_1_2A519C/fn_1_2A4210/fn_1_2A5A9C/fn_1_2A1F60 ctors).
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

extern "C" {
extern char lbl_1_data_37C24;

typedef void (*SlotFn_fn_1_2AAA98_1)(void*, void*, void*);
typedef f32 (*SlotFn_fn_1_2AACD0_1)(void *);
typedef s32 (*SlotFn_fn_1_2AAD44_1)(void*, s32);

extern "C" {
void fn_1_2AAA98(void *arg0, void *arg1, s32 arg2);
s32 fn_1_2AAC60(void *arg0, s32 arg1);
void fn_1_2AACD0(void *arg0);
void fn_1_2AAD44(void *arg0, void* *arg1);
void fn_1_2AADA4(void *arg0, s32 arg1);
void* fn_1_236D64(u32 arg0, int align);
void *fn_1_264330(void *arg0);
double floor(double x);
double ceil(double x);
void fn_1_265CB8(void* arg0_, void* arg1_);
s32 fn_1_27B204(u32, s32);
s32 fn_1_27B270(u32);
void * fn_1_27B300(void *);
void* fn_1_27B30C(void* self);
void * fn_1_2A1F60(void *arg0);
void * fn_1_2A4210(void *arg0);
void * fn_1_2A519C(void *arg0);
void fn_1_2A52FC(void *arg0, void *arg1, f32 farg0);
void * fn_1_2A5A9C(void *arg0);
s32 fn_1_2AA8D8(void* list);
s32 fn_1_2AA8E0(void *arg0, s32 arg1);
s32 fn_1_2AB768(void *);

void fn_1_2AAA98(void *arg0, void *arg1, s32 arg2);
s32 fn_1_2AAC60(void *arg0, s32 arg1) {
    if ((u32) *(u32*)((char*)(arg0)  + 0x70) != 0U) {
        fn_1_27B270(*(u32*)((char*)arg0 + 0x70));
        fn_1_27B204((s32)(*(s32*)((char*)(arg0)  + 0x70)), arg1);
        return *(s32 *)((char *)fn_1_27B30C(*(void **)((char *)arg0 + 0x70)) + 0x4) != 0;
    }
    return 0;
}
void fn_1_2AACD0(void *arg0);
void fn_1_2AAD44(void *arg0, void* *arg1);
void fn_1_2AADA4(void *arg0, s32 arg1);

}
}
