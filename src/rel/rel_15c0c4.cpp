// REL unit .text 0x15C0C4..0x15C204: two node builders of the
// equiv_14dc7c shape. fn_1_15C0C4 zeroes self->8->8->0x4C first;
// fn_1_15C16C does not. Both allocate a 0x10-byte node through the
// allocator vtable +0x1C of self->0, fill it (owner, three successive
// vtable stores at +4 with the last winning, the self->8 pointer at
// +8), install it at self->8->0x10 and return 0x14 / 0x15.
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1DA68;
extern char lbl_1_data_1DA90;
}

struct Rel15C0C4Node {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

extern "C" int fn_1_15C0C4(void* self) {
    void* inner = *(void**)((char*)self + 8);
    void* sub = *(void**)((char*)inner + 8);
    *(u32*)((char*)sub + 0x4C) = 0;
    TwinAllocator* a = *(TwinAllocator**)self;
    void* b = *(void**)((char*)self + 8);
    Rel15C0C4Node* node = (Rel15C0C4Node*)a->alloc(0x10);
    if (node != 0) {
        node->owner = a;
        node->vt = &lbl_1_data_1C858;
        node->vt = &lbl_1_data_1C844;
        node->vt = &lbl_1_data_1DA68;
        node->f8 = b;
        node->fC = 0;
    }
    *(Rel15C0C4Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
    return 0x14;
}

extern "C" int fn_1_15C16C(void* self) {
    TwinAllocator* a = *(TwinAllocator**)self;
    void* b = *(void**)((char*)self + 8);
    Rel15C0C4Node* node = (Rel15C0C4Node*)a->alloc(0x10);
    if (node != 0) {
        node->owner = a;
        node->vt = &lbl_1_data_1C858;
        node->vt = &lbl_1_data_1C844;
        node->vt = &lbl_1_data_1DA90;
        node->f8 = b;
        node->fC = 1;
    }
    *(Rel15C0C4Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
    return 0x15;
}
