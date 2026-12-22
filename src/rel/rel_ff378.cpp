// REL .text 0xFF378..0xFF674 (HUD): binds a model to the element and releases it.
#include "dolphin/types.h"
#include "ig/ig_object.h"

struct HudModelRef {
    igObject* p;
    HudModelRef(igObject* object) : p(object) {}
    ~HudModelRef() { if (p) p->release(); }
};

struct HudModel {
    u8 _00[4];
    void* vtable;
    u8 _08[0x58];
    igObject* model;  /* 0x60 */
    u8 _64[8];
    s32 sound;        /* 0x6C */
};

extern "C" {
extern char* lbl_1_bss_730;
extern void* lbl_1_bss_43CDC;
extern void* lbl_8023EBE8;
extern char lbl_1_data_1543C[];
igObject* fn_8008C8E0(void* pool);
igObject* fn_8008BA80(void* pool);
igObject* fn_1_1DAC38(void* pool);
igU8 fn_8005A5AC(void* object, void* meta);
void fn_8005B9F8(void* list, void* object);
void fn_1_EFE38(void* self, void* object);
void fn_1_EFC8C(void* self, s32 flag);
void fn_1_103308(void* mgr, s32 id);
void fn_80006E00(void* p);
}

static inline igObject* Cast(igObject* object) {
    if (object && fn_8005A5AC(object, lbl_8023EBE8))
        return object;
    return 0;
}

#define VCALL(obj, off) (*(void (**)(void*, s32))(*(char**)(obj) + (off)))

extern "C" void fn_1_FF378(HudModel* self, igObject* model) {
    if (model)
        model->addRef();
    if (self->model)
        self->model->release();
    self->model = model;

    HudModelRef a(fn_8008C8E0(*(void**)(lbl_1_bss_730 + 0x70)));
    VCALL(a.p, 0x74)(a.p, 0);
    HudModelRef b(fn_8008BA80(*(void**)(lbl_1_bss_730 + 0x70)));
    VCALL(b.p, 0x78)(b.p, 1);
    VCALL(b.p, 0x74)(b.p, 0);

    model = Cast(model);
    if (model) {
        fn_8005B9F8(*(void**)((char*)model + 0x20), a.p);
        fn_8005B9F8(*(void**)((char*)model + 0x20), b.p);
    }

    HudModelRef c(fn_1_1DAC38(*(void**)(lbl_1_bss_730 + 0x70)));
    fn_1_EFE38(self, c.p);
}

extern "C" void fn_1_FF540(HudModel* self) {
    if (self->sound != -1) {
        fn_1_103308(lbl_1_bss_43CDC, self->sound);
        self->sound = -1;
    }
}

extern "C" HudModel* fn_1_FF58C(HudModel* self, short flag) {
    if (self != 0) {
        self->vtable = lbl_1_data_1543C;
        if (self->model)
            self->model->release();
        self->model = 0;
        fn_1_FF540(self);
        if (&self->model != 0) { /* member destructor */
            if (self->model)
                self->model->release();
        }
        fn_1_EFC8C(self, 0);
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}
