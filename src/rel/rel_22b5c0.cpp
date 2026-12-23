// REL unit 0x22B5C0..0x22B70C: vvLightStateSetListList_getMetaObject: meta-object builder in the same shape as vvScalableLightSet_getMetaObject
// (flags at lbl_604D8+0x449/+0x44A, fn_80057240 with base+0x468, then the
// refcounted move into self->0). Variadic fn_80057240, prototype unknown.
#include "rel/twins.h"

extern "C" {
void fn_800590E4(void* p);
void fn_80057240(...);
void igObjectList_getMetaObject();
void fn_1_17B238();
void fn_1_22B500();
void fn_1_22B70C();
void fn_1_22B760();
void fn_1_22B96C();
extern char lbl_1_data_3305C[];
extern char lbl_1_data_33064[];
extern char lbl_1_data_3307C[];
extern char lbl_1_data_33084[];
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

extern "C" void vvLightStateSetListList_getMetaObject(void* self) {
    u8* base = lbl_1_bss_604D8;
    if (base[0x44A] == 0) {
        base[0x449] = 0;
        base[0x44A] = 1;
    }
    if (base[0x449] == 0) {
        base[0x449] = 1;
    }
    void* out = 0;
    fn_80057240(&out, 0, base + 0x468, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238,
                (void*)fn_1_22B70C, (void*)lbl_1_data_33064, (void*)igObjectList_getMetaObject,
                0x14, (void*)fn_1_22B500, 0, 0, 0, (void*)lbl_1_data_3305C);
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
