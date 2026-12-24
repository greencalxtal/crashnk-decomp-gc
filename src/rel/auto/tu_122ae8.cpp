// REL unit .text 0x122AE8-0x122CD0: model widget.
#include "rel/postrace_121024.h"

extern "C" {
void* fn_1_68E30(void* pool, void* name, s32 a, void* d);
void fn_1_6C3A8(void* stream, void* quat);
void* fn_1_6C4B4(void* obj);
void fn_8005B9F8(void* list, void* value);
void* fn_8008C8E0(void* a);
void fn_800A70F4(f32* m, const f32* s);
void fn_800AAE38(void* quat, f32 x, f32 y, f32 z);
void* fn_800F5AD0(void* a);

extern void* lbl_1_bss_16CB0;
extern char lbl_1_data_178CC[];
extern f32 lbl_1_rodata_16028;
extern f32 lbl_1_rodata_16088;
}

// vtable at +0, slot 0x74.
struct Obj8C8E0 {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6C(); virtual void v70();
    virtual void v74(s32 flag);
};

extern "C" void* fn_1_122AE8(char* self, void* owner, void* name) {
    initWidget(self, owner);
    FLD(void*, self, 4) = lbl_1_data_178CC;
    FLD(void*, self, 0x28) = 0;
    FLD(f32, self, 0x2C) = lbl_1_rodata_16018;
    FLD(f32, self, 0x30) = lbl_1_rodata_16018;
    FLD(f32, self, 0x34) = lbl_1_rodata_16018;
    FLD(void*, self, 0x38) = 0;

    // Retail leaves &lbl_1_rodata_16018 in the fourth argument register.
    FLD(void*, self, 0x38) = fn_1_68E30(lbl_1_bss_16CB0, name, 1, &lbl_1_rodata_16018);
    FLD(u8, *FLD(void**, self, 0x38), 0x60) = 0;
    FLD(u8, *FLD(void**, self, 0x38), 0x108) = 1;

    f32 quat[4];
    fn_800AAE38(quat, lbl_1_rodata_16088, lbl_1_rodata_16018, lbl_1_rodata_16018);
    fn_1_6C3A8(FLD(void*, self, 0x38), quat);

    f32 scale[3];
    scale[0] = lbl_1_rodata_16028;
    scale[1] = lbl_1_rodata_16028;
    scale[2] = lbl_1_rodata_16028;
    fn_800A70F4((f32*)fn_1_6C4B4(FLD(void*, self, 0x38)), scale);

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x28));
    FLD(void*, self, 0x28) = fn_800F5AD0(pool);

    Obj8C8E0* ref = (Obj8C8E0*)fn_8008C8E0(FLD(void*, lbl_1_bss_730, 0x58));
    ref->v74(1);
    fn_8005B9F8(FLD(void*, FLD(void*, self, 0x28), 0x20), ref);
    fn_80112E94(FLD(void*, self, 0x28), *FLD(void**, self, 0x38));
    release(ref);
    return self;
}
