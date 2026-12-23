// main_rel unit .text 0x230F80-0x231134: removes an object from the SsManager.
#include "rel/vv_stencil_ops.h"

struct SsAlloc {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* v1C(u32 size);
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(void* p);
};

extern "C" {
int fn_1_2311D8(SsManager* self, void* key);
void fn_1_23121C(SsManager* self, SsHost* obj);
void fn_1_23293C(void* list, void* obj);
}

extern "C" void fn_1_230F80(SsManager* self, void* obj) {
    int index = fn_1_2311D8(self, obj);
    if (index == -1) return;
    fn_1_23293C(self->f74, obj);
    // retail leaves this register uninitialised when the entry owns no items
    SsDeletable* item = 0;
    for (int k = 0; k < (s32)self->arr.data[index].fC; k++) {
        SsHost* host = (SsHost*)self->f64;
        item = host->f10->items[self->arr.data[index].f8];
        fn_1_23C880(host, item);
    }
    for (int j = index + 1; j < self->arr.size; j++) {
        self->arr.data[j].f8 -= self->arr.data[index].fC;
    }
    SsEntry* e = &self->arr.data[index];
    if (e->flag) {
        ((SsAlloc*)self->f0)->v2C(e->obj);
        delete item;
    } else if (e->obj != self->f64) {
        fn_1_23121C(self, (SsHost*)e->obj);
    }
    self->arr.size--;
    for (int n = index; n < self->arr.size; n++) {
        self->arr.data[n] = self->arr.data[n + 1];
    }
    if (self->arr.size == 0) {
        fn_1_23121C(self, (SsHost*)self->f64);
        self->f64 = 0;
    }
}
