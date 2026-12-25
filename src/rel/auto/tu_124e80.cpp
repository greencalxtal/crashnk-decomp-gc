// main_rel unit .text 0x124E80-0x12517C: a post-race banner of three sprites.
#include "rel/postrace_121024.h"

extern "C" {
void* fn_800F5AD0(void* pool);
void* fn_8009ACD8(void* pool);
void fn_8005B9F8(void* list, void* value);
extern char lbl_1_data_1780C[];
extern f32 lbl_1_rodata_16028;
void* fn_1_124EEC(char* self, void* owner, void* data, char* layout);
}

extern "C" void* fn_1_124E80(void* owner, void* data, void* layout) {
    char* self = (char*)VCALL(FnAlloc, owner, 0x1C)(owner, 0x58);
    if (self) {
        self = (char*)fn_1_124EEC(self, owner, data, (char*)layout);
    }
    return self;
}

static inline void addSprite(char* self, void* owner, s32 off, char* name) {
    FLD(void*, self, off) = fn_1_122A84(owner, name);
    attach(FLD(void*, self, 0x34), FLD(void*, self, off));
}

extern "C" void* fn_1_124EEC(char* self, void* owner, void* data, char* layout) {
    char* str = lbl_1_data_16DB0;
    initWidget(self, owner);
    FLD(void*, self, 4) = lbl_1_data_1780C;
    FLD(f32, self, 0x28) = lbl_1_rodata_16018;
    FLD(f32, self, 0x2C) = lbl_1_rodata_16018;
    FLD(f32, self, 0x30) = lbl_1_rodata_16018;
    FLD(void*, self, 0x34) = 0;
    FLD(char*, self, 0x44) = layout;
    FLD(u8, self, 0x48) = 0;
    FLD(f32, self, 0x4C) = lbl_1_rodata_16028;
    FLD(f32, self, 0x50) = lbl_1_rodata_16018;
    FLD(void*, self, 0x54) = data;

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, self, 0x34));
    FLD(void*, self, 0x34) = fn_800F5AD0(pool);

    void* ref = fn_8009ACD8(FLD(void*, lbl_1_bss_730, 0x58));
    VCALL(FnSetInt, ref, 0x74)(ref, 0);
    fn_8005B9F8(FLD(void*, FLD(void*, self, 0x34), 0x20), ref);

    addSprite(self, owner, 0x38, str + 0x79C);
    addSprite(self, owner, 0x3C, str + 0x7A4);
    addSprite(self, owner, 0x40, str + 0x7AC);

    char* lay = FLD(char*, self, 0x44);
    Vec3f from;
    from.x = FLD(f32, lay, 0x110);
    from.y = FLD(f32, lay, 0x114);
    from.z = lbl_1_rodata_16018;
    ((Node*)self)->setPos(&from);
    lay = FLD(char*, self, 0x44);
    Vec3f to;
    to.x = FLD(f32, lay, 0x118);
    to.y = FLD(f32, lay, 0x11C);
    to.z = lbl_1_rodata_16018;
    ((Node*)self)->slideTo(FLD(s32, lay, 0x120), FLD(f32, lay, 0x124), &to);

    release(ref);
    return self;
}
