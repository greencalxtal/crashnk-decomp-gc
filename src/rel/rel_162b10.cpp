// REL unit .text 0x162B10..0x162CBC: mode dispatch on the second argument: modes
// 7/4/5 build single 0x10-byte nodes with the DDBC/DC54/DD44
// vtables and 1 at +0xC (mode 5 first writes 2 to
// self->8->8->0x4C), other modes return 0xA. Nodes come from the
// allocator at vtable+0x1C and are installed at self->8->0x10.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1DDBC;
extern char lbl_1_data_1DC54;
extern char lbl_1_data_1DD44;
}

struct Rel162B10Node {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

extern "C" int fn_1_162B10(void* self, int mode) {
    switch (mode) {
    case 7: {
        TwinAllocator* a = *(TwinAllocator**)self;
        void* b = *(void**)((char*)self + 8);
        Rel162B10Node* node = (Rel162B10Node*)a->alloc(0x10);
        if (node != 0) {
            node->owner = a;
            node->vt = &lbl_1_data_1C858;
            node->f8 = b;
            node->fC = 1;
            node->vt = &lbl_1_data_1C844;
            node->vt = &lbl_1_data_1DDBC;
        }
        *(Rel162B10Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        return 1;
    }
    case 4: {
        TwinAllocator* a = *(TwinAllocator**)self;
        void* b = *(void**)((char*)self + 8);
        Rel162B10Node* node = (Rel162B10Node*)a->alloc(0x10);
        if (node != 0) {
            node->owner = a;
            node->vt = &lbl_1_data_1C858;
            node->f8 = b;
            node->fC = 1;
            node->vt = &lbl_1_data_1C844;
            node->vt = &lbl_1_data_1DC54;
        }
        *(Rel162B10Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        return 1;
    }
    case 5: {
        void* inner5 = *(void**)((char*)self + 8);
        void* sub5 = *(void**)((char*)inner5 + 8);
        *(u32*)((char*)sub5 + 0x4C) = 2;
        TwinAllocator* a = *(TwinAllocator**)self;
        void* b = *(void**)((char*)self + 8);
        Rel162B10Node* node = (Rel162B10Node*)a->alloc(0x10);
        if (node != 0) {
            node->owner = a;
            node->vt = &lbl_1_data_1C858;
            node->f8 = b;
            node->fC = 1;
            node->vt = &lbl_1_data_1C844;
            node->vt = &lbl_1_data_1DD44;
        }
        *(Rel162B10Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        return 1;
    }
    case 6:
    default:
        return 0xA;
    }
}
