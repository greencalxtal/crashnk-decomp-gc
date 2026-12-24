// main_rel unit .text 0x13B6EC-0x13B864
//
// Device list: insert a named device into the search list; poll all devices.

#include "vvfs.h"

struct VVFsList {
    void* _00;
    int count;       // 0x04
    char* names[6];  // 0x08
    void* items[6];  // 0x20
    int used;        // 0x38
    void* list[6];   // 0x3C
};

static inline void* find(VVFsList* self, const char* name) {
    for (int i = 0; i < self->count; i++) {
        if (fn_8003D81C(self->names[i], name) == 0)
            return self->items[i];
    }
    return 0;
}

extern "C" int fn_1_13B6EC(VVFsList* self, int index, const char* name) {
    if (self->used >= 6)
        return 0;
    if (index > self->used)
        return 0;
    void* device = find(self, name);
    if (device == 0)
        return 0;
    for (int i = self->used; i > index; i--)
        self->list[i] = self->list[i - 1];
    self->list[index] = device;
    self->used++;
    return 1;
}

extern "C" int fn_1_13B7E8(VVFsList* self) {
    int all = 1;
    for (int i = 0; i < self->count; i++) {
        void* object = self->items[i];
        if (((VVFs*)object)->vA0() == 0)
            all = 0;
    }
    return all;
}
