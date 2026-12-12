// REL unit .text 0x15C384..0x15C770: mode dispatch on the second
// argument (the equiv_14edc0 family shape):
//   mode 1: when the inner object's +0x17 byte is set, or its +0x1C
//     object's vtable +0x60 method returns a nonzero byte, builds a
//     three-node chain (0x10-byte nodes with lbl_1_data_1DA18 /
//     lbl_1_data_1DA90 at +0xC = 0, then a 0x18-byte node with
//     lbl_1_data_1C93C linking the first two at +0x10/+0x14). Otherwise
//     stores the +0x1C object's +0x80 method result at inner+0x34 and
//     builds the single lbl_1_data_1DA90 node (1 at +0xC). Returns 1.
//   mode 2: writes 7 to inner+0x4C, then builds the same chain with
//     lbl_1_data_1DA68 nodes. Returns 1.
//   default: when fn_1_145A60(self) returns a nonzero byte, returns
//     0x12 without building; else builds the single node and returns
//     0x12.
// Every build goes through the allocator vtable +0x1C of self->0 and
// installs the result at self->8->0x10.
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1DA18;
extern char lbl_1_data_1DA90;
extern char lbl_1_data_1C93C;
extern char lbl_1_data_1DA68;
unsigned char fn_1_145A60(void* self);
}

struct Rel15C384Node {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

struct Rel15C384BigNode {
    void* owner;    // 0x00
    void* vt;       // 0x04
    void* f8;       // 0x08
    u32 fC;         // 0x0C
    void* f10;      // 0x10
    void* f14;      // 0x14
};

struct Rel15C384Half {
    u8 pad0[0x17];
    u8 f17;         // 0x17
    u8 pad18[4];
    void* f1C;      // 0x1C
    u8 pad20[0x34 - 0x20];
    u32 f34;        // 0x34
    u8 pad38[0x4C - 0x38];
    u32 f4C;        // 0x4C
};

extern "C" int fn_1_15C384(void* self, int mode) {
    switch (mode) {
    case 1: {
        void* mid = *(void**)((char*)self + 8);
        Rel15C384Half* inner = (Rel15C384Half*)*(void**)((char*)mid + 8);
        int chain = 0;
        if (inner->f17 == 0) {
            void** vt = *(void***)((char*)inner->f1C + 4);
            int r = ((int (*)(void*))vt[0x18])(inner->f1C);
            if ((u8)r == 0) {
                void* mid2 = *(void**)((char*)self + 8);
                void* inner2 = *(void**)((char*)mid2 + 8);
                void* obj = *(void**)((char*)inner2 + 0x1C);
                void** vt2 = *(void***)((char*)obj + 4);
                int r2 = ((int (*)(void*))vt2[0x20])(obj);
                *(u32*)((char*)inner2 + 0x34) = (u32)r2;
                TwinAllocator* a = *(TwinAllocator**)self;
                void* b = *(void**)((char*)self + 8);
                Rel15C384Node* node = (Rel15C384Node*)a->alloc(0x10);
                if (node != 0) {
                    node->owner = a;
                    node->vt = &lbl_1_data_1C858;
                    node->vt = &lbl_1_data_1C844;
                    node->vt = &lbl_1_data_1DA90;
                    node->f8 = b;
                    node->fC = 1;
                }
                *(Rel15C384Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
                return 1;
            }
        }
        TwinAllocator* a = *(TwinAllocator**)self;
        void* b = *(void**)((char*)self + 8);
        Rel15C384Node* na = (Rel15C384Node*)a->alloc(0x10);
        if (na != 0) {
            na->owner = a;
            na->vt = &lbl_1_data_1C858;
            na->vt = &lbl_1_data_1C844;
            na->vt = &lbl_1_data_1DA18;
            na->f8 = b;
            na->fC = 0;
        }
        TwinAllocator* a2 = *(TwinAllocator**)self;
        void* b2 = *(void**)((char*)self + 8);
        Rel15C384Node* nb = (Rel15C384Node*)a2->alloc(0x10);
        if (nb != 0) {
            nb->owner = a2;
            nb->vt = &lbl_1_data_1C858;
            nb->vt = &lbl_1_data_1C844;
            nb->vt = &lbl_1_data_1DA90;
            nb->f8 = b2;
            nb->fC = 0;
        }
        TwinAllocator* a3 = *(TwinAllocator**)self;
        void* b3 = *(void**)((char*)self + 8);
        Rel15C384BigNode* nc = (Rel15C384BigNode*)a3->alloc(0x18);
        if (nc != 0) {
            nc->owner = a3;
            nc->vt = &lbl_1_data_1C858;
            nc->vt = &lbl_1_data_1C844;
            nc->vt = &lbl_1_data_1C93C;
            nc->f8 = b3;
            nc->fC = 0;
            nc->f10 = na;
            nc->f14 = nb;
        }
        *(Rel15C384BigNode**)((char*)*(void**)((char*)self + 8) + 0x10) = nc;
        return 1;
    }
    case 2: {
        void* mid = *(void**)((char*)self + 8);
        void* inner = *(void**)((char*)mid + 8);
        *(u32*)((char*)inner + 0x4C) = 7;
        TwinAllocator* a = *(TwinAllocator**)self;
        void* b = *(void**)((char*)self + 8);
        Rel15C384Node* na = (Rel15C384Node*)a->alloc(0x10);
        if (na != 0) {
            na->owner = a;
            na->vt = &lbl_1_data_1C858;
            na->vt = &lbl_1_data_1C844;
            na->vt = &lbl_1_data_1DA68;
            na->f8 = b;
            na->fC = 0;
        }
        TwinAllocator* a2 = *(TwinAllocator**)self;
        void* b2 = *(void**)((char*)self + 8);
        Rel15C384Node* nb = (Rel15C384Node*)a2->alloc(0x10);
        if (nb != 0) {
            nb->owner = a2;
            nb->vt = &lbl_1_data_1C858;
            nb->vt = &lbl_1_data_1C844;
            nb->vt = &lbl_1_data_1DA68;
            nb->f8 = b2;
            nb->fC = 0;
        }
        TwinAllocator* a3 = *(TwinAllocator**)self;
        void* b3 = *(void**)((char*)self + 8);
        Rel15C384BigNode* nc = (Rel15C384BigNode*)a3->alloc(0x18);
        if (nc != 0) {
            nc->owner = a3;
            nc->vt = &lbl_1_data_1C858;
            nc->vt = &lbl_1_data_1C844;
            nc->vt = &lbl_1_data_1C93C;
            nc->f8 = b3;
            nc->fC = 0;
            nc->f10 = na;
            nc->f14 = nb;
        }
        *(Rel15C384BigNode**)((char*)*(void**)((char*)self + 8) + 0x10) = nc;
        return 1;
    }
    default: {
        if ((u8)fn_1_145A60(self) != 0) {
            return 0x12;
        }
        TwinAllocator* a = *(TwinAllocator**)self;
        void* b = *(void**)((char*)self + 8);
        Rel15C384Node* node = (Rel15C384Node*)a->alloc(0x10);
        if (node != 0) {
            node->owner = a;
            node->vt = &lbl_1_data_1C858;
            node->vt = &lbl_1_data_1C844;
            node->vt = &lbl_1_data_1DA90;
            node->f8 = b;
            node->fC = 1;
        }
        *(Rel15C384Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        return 0x12;
    }
    }
    (void)0;
    return 0x12;
}
