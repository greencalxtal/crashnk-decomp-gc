// REL unit .text 0x2AA8E0..0x2AA9E8 (carved from auto/tu_2aa8e0):
// accessor fn_1_2AA8E0; add-if-absent fn_1_2AA8F0
// (fn_1_288640/fn_1_23A1C8/fn_1_231E50, fn_1_2AB974 tail);
// erase fn_1_2AA9E8 (fn_1_25AE08, fn_1_97CE0).  EQUIVALENT,
// not matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
#define NULL 0



extern "C" {
s32 fn_1_2AA8E0(void *arg0, s32 arg1);
void fn_1_2AA8F0(void *arg0, void *arg1, u8 arg2);
void fn_1_2AA9E8(void *arg0, void *arg1);
void fn_1_231E50(void* self, void* end, int one, void** item);
void fn_1_23A1C8(void* vec_, s32* pos, u32 n, s32* value);
void* fn_1_25AE08(void* arg0_, void* arg1_);
void fn_1_288640(void* p, void* v);
s32 fn_1_2A6C20(void * *arg0, void * *arg1);
void fn_1_2AB974(s32 *, s32 *, s32 *);
u32* fn_1_97CE0(void* self, u32* elem);

s32 fn_1_2AA8E0(void *arg0, s32 arg1) {
    return *(s32 *)((char *)(*(void **)((char *)arg0 + 0x38)) + arg1 * 4);
}
void fn_1_2AA8F0(void *arg0, void *arg1, u8 arg2) {
    f32 _cspbuf32[20];
    struct { void *p; s32 flags; } entry;
    void *sp8loc;
    u32 temp_r3;
    u32 temp_r4;
    u32 temp_r5;

    sp8loc = arg1;
    fn_1_288640(arg1, arg0);
    fn_1_23A1C8((void *)((char *)arg0 + 0x30), (s32 *)((char *)(*(void **)((char *)arg0 + 0x38)) + *(u32 *)((char *)arg0 + 0x34) * 4), 1, (s32 *)&sp8loc);
    if (fn_1_2A6C20((void **)sp8loc, (void **)arg0) == 0) {
        entry.p = arg0;
        entry.flags &= ~0xFFFFFF00;
        entry.flags &= ~0xFF;
        fn_1_231E50((void *)((char *)sp8loc + 8), (void *)((char *)(*(void **)((char *)sp8loc + 0x10)) + *(u32 *)((char *)sp8loc + 0xC) * 8), 1, (void **)&entry);
    }
    if (arg2 != 0) {
        temp_r3 = *(u32*)((char*)(arg0)  + 0x38);
        temp_r5 = temp_r3 + (*(u32*)((char*)(arg0)  + 0x34) * 4);
        temp_r4 = temp_r5 - 4;
        if ((temp_r3 != temp_r4) && (temp_r4 != temp_r5)) {
            fn_1_2AB974((s32 *)temp_r3, (s32 *)temp_r4, (s32 *)temp_r5);
        }
    }
}
void fn_1_2AA9E8(void *arg0, void *arg1) {
    u32 *var_r4;
    u32 *var_r4_2;
    u32 *temp_r3;

    var_r4 = *(u32 **)((char*)(arg0)  + 0x38);
    temp_r3 = (u32 *)((char *)var_r4 + (*(u32 *)((char *)arg0 + 0x34) * 4));
loop_2:
    if ((var_r4 != temp_r3) && (*var_r4 != (u32)arg1)) {
        var_r4 = (u32 *)((char*)(u32 *)((char*)var_r4 + 4));
        goto loop_2;
    }
    fn_1_25AE08((void *)((char *)arg0 + 0x30), (void *)var_r4);
    var_r4_2 = *(u32 **)((char*)(arg1)  + 0x10);
loop_8:
    if (var_r4_2 < (u32 *)((char *)(*(void **)((char *)arg1 + 0x10)) + *(u32 *)((char *)arg1 + 0xC) * 8)) {
        if (*var_r4_2 == (u32)arg0) {
            var_r4_2 = fn_1_97CE0((void *)((char *)arg1 + 8), var_r4_2);
        } else {
            var_r4_2 = (u32 *)((char*)(u32 *)((char*)var_r4_2 + 8));
        }
        goto loop_8;
    }
}

}
