// main_rel unit .text 0x266220-0x2663B0
// Destructor of the Havok BV data cache built by fn_1_265FBC.
#include "global.h"

struct Del2662 {
    virtual ~Del2662();
};

extern "C" {
extern char lbl_1_data_3CF0;
extern char lbl_1_data_33E84;
extern char lbl_1_data_34068;
extern char lbl_1_data_360FC;
extern char lbl_1_data_3612C;
void fn_1_23A7E4(void** iterator);
void fn_1_266E50(void* map, void* root);
void fn_1_266D50(void* map, void* root);
void fn_1_2A6B1C(void* p, int flag);
void fn_1_2321F8(void* p, int flag);
void fn_1_236F64(void* p, int size, int tag);
}

struct Cache2662 {
    void* vtable;       // 0x00
    u32 size;           // 0x04
    void* listenerVt;   // 0x08
    u32 padC;
    u8 member10[0xC];   // 0x10
    u32 pad1C;          // 0x1C: body map
    void* bodyRoot;     // 0x20: also the map's end node
    u32 pad24;
    void* bodyFirst;    // 0x28
    Del2662* object2C;  // 0x2C
    u32 keyMap;         // 0x30: shape key map
    void* keyRoot;      // 0x34
};

extern "C" Cache2662* fn_1_266220(Cache2662* self, s16 flag) {
    if (self != 0) {
        self->vtable = &lbl_1_data_3612C;
        self->listenerVt = &lbl_1_data_3612C + 0xC;
        // retail walks the body map without doing anything per entry
        void* it = self->bodyFirst;
        while (it != &self->bodyRoot) {
            fn_1_23A7E4(&it);
        }
        delete self->object2C;
        if (self->keyRoot != 0) {
            fn_1_266E50(&self->keyMap, self->keyRoot);
        }
        if (self->bodyRoot != 0) {
            fn_1_266D50(&self->pad1C, self->bodyRoot);
        }
        self->listenerVt = &lbl_1_data_33E84;
        fn_1_2A6B1C(&self->listenerVt, 1);
        fn_1_2321F8(self->member10, 0);
        self->listenerVt = &lbl_1_data_3CF0;
        self->vtable = &lbl_1_data_360FC;
        self->vtable = &lbl_1_data_34068;
        self->vtable = &lbl_1_data_3CF0;
        if (flag > 0) {
            fn_1_236F64(self, self->size, 0x13);
        }
    }
    return self;
}
