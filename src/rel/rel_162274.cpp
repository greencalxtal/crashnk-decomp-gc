// REL unit .text 0x162274..0x1628C4: mode dispatch on the second
// argument (fn_1_162274: modes 7/4/5 build single 0x10-byte nodes with
// the DDBC/DC54/DD44 vtables and 1 at +0xC, mode 5 first writes 2 to
// self->8->8->0x4C, other modes return 5) and on the word at
// self->8->8->0x34 (fn_1_162420: words 9/6/12/8/7/10/5 and default
// build single nodes and return 1). Nodes come from the allocator at
// vtable+0x1C and are installed at self->8->0x10.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
#include "rel/twins.h"

extern "C" {
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C844;
extern char lbl_1_data_1DDBC;
extern char lbl_1_data_1DC54;
extern char lbl_1_data_1DD44;
extern char lbl_1_data_1DD94;
extern char lbl_1_data_1DED4;
extern char lbl_1_data_1DEC0;
extern char lbl_1_data_1DE20;
extern char lbl_1_data_1DDA8;
}

struct Rel162274Node {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

extern "C" int fn_1_162274(void* self, int mode) {
    switch (mode) {
    case 7: {
        TwinAllocator* a = *(TwinAllocator**)self;
        void* b = *(void**)((char*)self + 8);
        Rel162274Node* node = (Rel162274Node*)a->alloc(0x10);
        if (node != 0) {
            node->owner = a;
            node->vt = &lbl_1_data_1C858;
            node->f8 = b;
            node->fC = 1;
            node->vt = &lbl_1_data_1C844;
            node->vt = &lbl_1_data_1DDBC;
        }
        *(Rel162274Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        return 1;
    }
    case 4: {
        TwinAllocator* a = *(TwinAllocator**)self;
        void* b = *(void**)((char*)self + 8);
        Rel162274Node* node = (Rel162274Node*)a->alloc(0x10);
        if (node != 0) {
            node->owner = a;
            node->vt = &lbl_1_data_1C858;
            node->f8 = b;
            node->fC = 1;
            node->vt = &lbl_1_data_1C844;
            node->vt = &lbl_1_data_1DC54;
        }
        *(Rel162274Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        return 1;
    }
    case 5: {
        void* inner5 = *(void**)((char*)self + 8);
        void* sub5 = *(void**)((char*)inner5 + 8);
        *(u32*)((char*)sub5 + 0x4C) = 2;
        TwinAllocator* a = *(TwinAllocator**)self;
        void* b = *(void**)((char*)self + 8);
        Rel162274Node* node = (Rel162274Node*)a->alloc(0x10);
        if (node != 0) {
            node->owner = a;
            node->vt = &lbl_1_data_1C858;
            node->f8 = b;
            node->fC = 1;
            node->vt = &lbl_1_data_1C844;
            node->vt = &lbl_1_data_1DD44;
        }
        *(Rel162274Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        return 1;
    }
    case 6:
    default:
        return 5;
    }
}

extern "C" int fn_1_162420(void* self) {
    void* sink = *(void**)((char*)self + 8);
    void* inner = *(void**)((char*)sink + 8);
    u32 word = *(u32*)((char*)inner + 0x34);
    switch (word) {
    case 9:
        {
            TwinAllocator* a = *(TwinAllocator**)self;
            void* b = sink;
            Rel162274Node* node = (Rel162274Node*)a->alloc(0x10);
            if (node != 0) {
                node->owner = a;
                node->vt = &lbl_1_data_1C858;
                node->f8 = b;
                node->fC = 0;
                node->vt = &lbl_1_data_1C844;
                node->vt = &lbl_1_data_1DC54;
            }
            *(Rel162274Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        }
        break;
    case 6:
    case 12:
        {
            TwinAllocator* a = *(TwinAllocator**)self;
            void* b = sink;
            Rel162274Node* node = (Rel162274Node*)a->alloc(0x10);
            if (node != 0) {
                node->owner = a;
                node->vt = &lbl_1_data_1C858;
                node->f8 = b;
                node->fC = 0xD;
                node->vt = &lbl_1_data_1C844;
                node->vt = &lbl_1_data_1DD94;
            }
            *(Rel162274Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        }
        break;
    case 8:
        {
            TwinAllocator* a = *(TwinAllocator**)self;
            void* b = sink;
            Rel162274Node* node = (Rel162274Node*)a->alloc(0x10);
            if (node != 0) {
                node->owner = a;
                node->vt = &lbl_1_data_1C858;
                node->f8 = b;
                node->fC = 1;
                node->vt = &lbl_1_data_1C844;
                node->vt = &lbl_1_data_1DED4;
            }
            *(Rel162274Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        }
        break;
    case 7:
        {
            TwinAllocator* a = *(TwinAllocator**)self;
            void* b = sink;
            Rel162274Node* node = (Rel162274Node*)a->alloc(0x10);
            if (node != 0) {
                node->owner = a;
                node->vt = &lbl_1_data_1C858;
                node->f8 = b;
                node->fC = 1;
                node->vt = &lbl_1_data_1C844;
                node->vt = &lbl_1_data_1DEC0;
            }
            *(Rel162274Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        }
        break;
    case 10:
        {
            TwinAllocator* a = *(TwinAllocator**)self;
            void* b = sink;
            Rel162274Node* node = (Rel162274Node*)a->alloc(0x10);
            if (node != 0) {
                node->owner = a;
                node->vt = &lbl_1_data_1C858;
                node->f8 = b;
                node->fC = 1;
                node->vt = &lbl_1_data_1C844;
                node->vt = &lbl_1_data_1DE20;
            }
            *(Rel162274Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        }
        break;
    case 5:
        {
            TwinAllocator* a = *(TwinAllocator**)self;
            void* b = sink;
            Rel162274Node* node = (Rel162274Node*)a->alloc(0x10);
            if (node != 0) {
                node->owner = a;
                node->vt = &lbl_1_data_1C858;
                node->f8 = b;
                node->fC = 1;
                node->vt = &lbl_1_data_1C844;
                node->vt = &lbl_1_data_1DDA8;
            }
            *(Rel162274Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        }
        break;
    default:
        {
            TwinAllocator* a = *(TwinAllocator**)self;
            void* b = sink;
            Rel162274Node* node = (Rel162274Node*)a->alloc(0x10);
            if (node != 0) {
                node->owner = a;
                node->vt = &lbl_1_data_1C858;
                node->f8 = b;
                node->fC = 0xD;
                node->vt = &lbl_1_data_1C844;
                node->vt = &lbl_1_data_1DD94;
            }
            *(Rel162274Node**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
        }
        break;
    }
    return 1;
}
