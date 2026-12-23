// main_rel unit .text 0x2312F0-0x23147C: finds an object's item by name.
#include "rel/vv_stencil_ops.h"

struct SsNamed {
    u8 pad0[0x14];
    const char* name;  // 0x14
};

extern "C" {
int strcmp(const char* a, const char* b);
int fn_8003D81C(const char* a, const char* b);
}

extern "C" void* fn_1_2312F0(SsManager* self, void* key, const char* name, u8 exact) {
    int index = ssFind(self, key);
    if (index == -1) return 0;
    SsEntry* e = &self->arr.data[index];
    if (e->flag) {
        // flagged entries carry their name in obj
        const char* own = (const char*)e->obj;
        void* item = ((SsHost*)self->f64)->f10->items[e->f8];
        if (exact) {
            if (strcmp(name, own) == 0) return item;
        } else {
            if (fn_8003D81C(name, own) == 0) return item;
        }
    } else {
        SsHost* obj = (SsHost*)e->obj;
        SsHostList* list = ((SsHost*)self->f64)->f10;
        for (int k = 0; k < (s32)self->arr.data[index].fC; k++) {
            void* item = list->items[k + self->arr.data[index].f8];
            SsNamed* found = (SsNamed*)fn_1_253160(*obj->f20->f0F8, item);
            const char* own = found->name;
            if (own != 0) {
                if (exact) {
                    if (strcmp(name, own) == 0) return item;
                } else {
                    if (fn_8003D81C(name, own) == 0) return item;
                }
            }
        }
    }
    return 0;
}
