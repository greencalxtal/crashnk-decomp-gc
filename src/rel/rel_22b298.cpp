// REL unit .text 0x22B298..0x22B3EC: vvScalableLightSet_getMetaObject. Sets the
// two init flags at lbl_604D8+0x449/+0x44A, then builds the meta object via
// fn_80057240 (13 words, variadic here: its prototype is not known) into a
// local, moves it into self->0 with the refcounts kept as in retail.
#include "rel/twins.h"

extern "C" {
void fn_800590E4(void* p);
void fn_80057240(...);
void igLightSet_getMetaObject();
void fn_1_22B0BC();
void fn_1_X0022B450();
void fn_1_22B4E0();
void fn_1_22B440();
void fn_1_22B3EC();
extern char lbl_1_data_33008[];
extern u8 lbl_1_bss_604D8[];
}

#define FIELD(T, base, off) (*(T*)((char*)(base) + (off)))

static void rc_inc(void* p) {
    FIELD(u32, p, 4) += 1;
}

static void rc_dec(void* p) {
    u32* refs = &FIELD(u32, p, 4);
    *refs -= 1;
    if ((*refs & 0x7FFFFF) == 0) {
        fn_800590E4(p);
    }
}

extern "C" void vvScalableLightSet_getMetaObject(void* self) {
    u8* base = lbl_1_bss_604D8;
    if (base[0x44A] == 0) {
        base[0x449] = 0;
        base[0x44A] = 1;
    }
    if (base[0x449] == 0) {
        base[0x449] = 1;
    }
    void* out = 0;
    fn_80057240(&out, 0, base + 0x454, (void*)igLightSet_getMetaObject, (void*)fn_1_22B440,
                (void*)fn_1_22B3EC, (void*)lbl_1_data_33008, 0x28,
                (void*)fn_1_22B0BC, 0, (void*)fn_1_X0022B450, (void*)fn_1_22B4E0, 0);
    void* local24 = out;
    if (out != 0) {
        rc_inc(out);
        rc_dec(out);
    }
    FIELD(void*, self, 0) = local24;
    if (FIELD(void*, self, 0) != 0) {
        rc_inc(FIELD(void*, self, 0));
    }
    if (local24 != 0) {
        rc_dec(local24);
    }
}
