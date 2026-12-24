// main_rel unit .text 0x13B8E0-0x13BB04
//
// Device list: run an operation on the listed devices until one succeeds.
// fn_1_13B96C asks the device named lbl_1_data_1AF8C to recover and retries.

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

extern "C" char lbl_1_data_1AF8C[];

extern "C" int fn_1_13B8E0(VVFsList* self, const char* a, int b) {
    for (int i = 0; i < self->used; i++) {
        void* device = self->list[i];
        if (((VVFs*)device)->v10(a, b) != 0)
            return 1;
    }
    return 0;
}

static inline u8 recover(VVFsList* self, const char* name, int flags) {
    if (flags & 0x80)
        return 1;
    void* device = find(self, lbl_1_data_1AF8C);
    if (device != 0 && *((u8*)device + 0x594) != 0) {
        char buf[0x100];
        strncpy(buf, name, 0x100);
        if (((VVFs*)device)->v10(buf, 0x100) != 0)
            return 1;
        return 0;
    }
    return 0;
}

extern "C" void* fn_1_13B96C(VVFsList* self, const char* name, int flags) {
    u8 retried = 0;
    for (;;) {
        for (int i = 0; i < self->used; i++) {
            void* device = self->list[i];
            void* file = ((VVFs*)device)->v14(name, flags);
            if (file != 0) {
                if (retried)
                    fn_1_13BB20(self, 1, 3, name);
                return file;
            }
        }
        if (!recover(self, name, flags))
            break;
        fn_1_13BB20(self, 1, retried ? 2 : 1, name);
        retried = 1;
    }
    return 0;
}
