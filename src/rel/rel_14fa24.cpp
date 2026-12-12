// REL unit .text 0x14FA24..0x14FB4C: mode dispatch on the second
// argument. Mode 4 allocates a 0x10-byte node through the allocator
// vtable +0x1C of self->0 (vtables lbl_1_data_1C858, lbl_1_data_1C844
// then lbl_1_data_1D328, 1 at +0xC, self->8 at +8) and installs it at
// self->8->0x10. Mode 5 first writes 5 to self->8->8->0x4C and does the
// same with lbl_1_data_1D4AC as the last vtable. Every path returns 0xD.
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1D328;
extern char lbl_1_data_1D4AC;
}

struct Rel14FA24Node {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

extern "C" int fn_1_14FA24(void* self, int mode) {
    switch (mode) {
    case 4: {
        TwinAllocator* a = *(TwinAllocator**)self;
        void* b = *(void**)((char*)self + 8);
        Rel14FA24Node* node = (Rel14FA24Node*)a->alloc(0x10);
        if (node != 0) {
            node->owner = a;
            node->vt = &lbl_1_data_1C858;
            node->vt = &lbl_1_data_1C844;
            node->vt = &lbl_1_data_1D328;
            node->f8 = b;
            node->fC = 1;
        }
        *(Rel14FA24Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        break;
    }
    case 5: {
        void* inner = *(void**)((char*)self + 8);
        void* sub = *(void**)((char*)inner + 8);
        *(u32*)((char*)sub + 0x4C) = 5;
        TwinAllocator* a = *(TwinAllocator**)self;
        void* b = *(void**)((char*)self + 8);
        Rel14FA24Node* node = (Rel14FA24Node*)a->alloc(0x10);
        if (node != 0) {
            node->owner = a;
            node->vt = &lbl_1_data_1C858;
            node->vt = &lbl_1_data_1C844;
            node->vt = &lbl_1_data_1D4AC;
            node->f8 = b;
            node->fC = 1;
        }
        *(Rel14FA24Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        break;
    }
    default:
        break;
    }
    return 0xD;
}
