// REL unit .text 0x157090..0x157384: fn_1_157090 is the fn_1_15D150
// shape (mode word at self->8->8->0x34, node installed at
// self->8->0x10, returns 1) with its own vtable chain: mode 5 builds
// lbl_1_data_1D740 (0x18 at +0xC) after zeroing inner+0x4C, or
// lbl_1_data_1D77C (1); mode 0x12 builds lbl_1_data_1D844 (1);
// otherwise lbl_1_data_1D768 (0). fn_1_1572DC zeroes
// self->8->8->0x4C, builds the lbl_1_data_1D740 node (0x18) and
// returns 4.
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1D740;
extern char lbl_1_data_1D77C;
extern char lbl_1_data_1D844;
extern char lbl_1_data_1D768;
}

struct Rel157090Node {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

#define REL157090_BUILD(vt3, fc)                                                     \
    do {                                                                             \
        TwinAllocator* a = *(TwinAllocator**)self;                                   \
        void* b = *(void**)((char*)self + 8);                                        \
        Rel157090Node* node = (Rel157090Node*)a->alloc(0x10);                        \
        if (node != 0) {                                                             \
            node->owner = a;                                                         \
            node->vt = &lbl_1_data_1C858;                                            \
            node->vt = &lbl_1_data_1C844;                                            \
            node->vt = &(vt3);                                                       \
            node->f8 = b;                                                            \
            node->fC = (fc);                                                         \
        }                                                                            \
        *(Rel157090Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;        \
    } while (0)

extern "C" int fn_1_157090(void* self) {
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
                void* inner3 = *(void**)((char*)*(void**)((char*)self + 8) + 8);
                *(u32*)((char*)inner3 + 0x4C) = 0;
                REL157090_BUILD(lbl_1_data_1D740, 0x18);
                return 1;
            }
        }
        REL157090_BUILD(lbl_1_data_1D77C, 1);
        return 1;
    }
    if (mode == 0x12) {
        REL157090_BUILD(lbl_1_data_1D844, 1);
        return 1;
    }
    REL157090_BUILD(lbl_1_data_1D768, 0);
    return 1;
}

extern "C" int fn_1_1572DC(void* self) {
    void* inner = *(void**)((char*)self + 8);
    void* sub = *(void**)((char*)inner + 8);
    *(u32*)((char*)sub + 0x4C) = 0;
    TwinAllocator* a = *(TwinAllocator**)self;
    void* b = *(void**)((char*)self + 8);
    Rel157090Node* node = (Rel157090Node*)a->alloc(0x10);
    if (node != 0) {
        node->owner = a;
        node->vt = &lbl_1_data_1C858;
        node->vt = &lbl_1_data_1C844;
        node->vt = &lbl_1_data_1D740;
        node->f8 = b;
        node->fC = 0x18;
    }
    *(Rel157090Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
    return 4;
}
