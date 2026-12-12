// REL unit .text 0x15D150..0x15D38C: reads the mode word at
// self->8->8->0x34 and installs a 0x10-byte node (through the allocator
// vtable +0x1C of self->0; owner, vtable chain, self->8 at +8) at
// self->8->0x10, returning 1 on every path:
//   mode 5: compares the result of the inner object's vtable +0x30
//     method against the result of its +0x1C object's +0x88 method;
//     when the latter is not smaller, calls the +0x1C object's +0x8C
//     method. Builds lbl_1_data_1D978 (0x18 at +0xC) when both tests
//     pass, else lbl_1_data_1DAA4 (1 at +0xC).
//   mode 0x12: builds lbl_1_data_1DB6C (1 at +0xC).
//   otherwise: builds lbl_1_data_1DA90 (0 at +0xC).
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1D978;
extern char lbl_1_data_1DAA4;
extern char lbl_1_data_1DB6C;
extern char lbl_1_data_1DA90;
}

struct Rel15D150Node {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

#define REL15D150_BUILD(vt3, fc)                                                     \
    do {                                                                             \
        TwinAllocator* a = *(TwinAllocator**)self;                                   \
        void* b = *(void**)((char*)self + 8);                                        \
        Rel15D150Node* node = (Rel15D150Node*)a->alloc(0x10);                        \
        if (node != 0) {                                                             \
            node->owner = a;                                                         \
            node->vt = &lbl_1_data_1C858;                                            \
            node->vt = &lbl_1_data_1C844;                                            \
            node->vt = &(vt3);                                                       \
            node->f8 = b;                                                            \
            node->fC = (fc);                                                         \
        }                                                                            \
        *(Rel15D150Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;        \
    } while (0)

extern "C" int fn_1_15D150(void* self) {
    void* mid = *(void**)((char*)self + 8);
    void* inner = *(void**)((char*)mid + 8);
    u32 mode = *(u32*)((char*)inner + 0x34);
    if (mode == 5) {
        void* obj = *(void**)((char*)inner + 0x1C);
        int a = ((int (*)(void*))(*(void***)((char*)inner + 4))[0xC])(inner);
        int b = ((int (*)(void*))(*(void***)((char*)obj + 4))[0x22])(obj);
        if (b >= a) {
            void* inner2 = *(void**)((char*)*(void**)((char*)self + 8) + 8);
            void* obj2 = *(void**)((char*)inner2 + 0x1C);
            int c = ((int (*)(void*))(*(void***)((char*)obj2 + 4))[0x23])(obj2);
            if ((u32)c >= 1) {
                REL15D150_BUILD(lbl_1_data_1D978, 0x18);
                return 1;
            }
        }
        REL15D150_BUILD(lbl_1_data_1DAA4, 1);
        return 1;
    }
    if (mode == 0x12) {
        REL15D150_BUILD(lbl_1_data_1DB6C, 1);
        return 1;
    }
    REL15D150_BUILD(lbl_1_data_1DA90, 0);
    return 1;
}
