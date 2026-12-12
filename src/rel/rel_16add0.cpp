// REL unit .text 0x16ADD0..0x16AFB0: teardown of the fn_1_16A808
// object. When the active byte at +0x20 is set, frees both buffer
// chains (+0x40 first, then +0x3C) level by level through allocator
// slot 0x2C (holder at each node's +0, argument at +4), then the
// +0x44 blob through slot 0x2C of the +0x38 holder. Calls slot 0xC
// on the holder at +4, installs the vtable chain AAC0/BE0/C10 at
// +0x24 (each guarded by a self+0x24 null test), and deletes through
// fn_80006E00 for a positive argument.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

extern "C" {
extern char lbl_1_data_AAC0;
extern char lbl_1_data_BE0;
extern char lbl_1_data_C10;
extern void fn_80006E00(void* obj);
}

struct Rel16ADD0Node {
    void* f0;        // 0x00 allocator holder
    void* f4;        // 0x04
};

struct Rel16ADD0Obj {
    u8 pad0[4];
    void* f4;             // 0x04
    u8 pad8[0x18];
    u8 f20;          // 0x20
    u8 pad21[3];
    void* f24;       // 0x24 vtable chain
    u8 pad28[0x10];
    Rel16ADD0Node* f38;   // 0x38
    Rel16ADD0Node* f3C;   // 0x3C
    Rel16ADD0Node* f40;   // 0x40
    void* f44;            // 0x44 blob
};

typedef void (*Rel16ADD0Free2C)(void* holder, void* arg);
typedef void (*Rel16ADD0SlotC)(void* holder);
#define REL16ADD0_FREE2C(node, arg) \
    do { \
        void* h_ = *(void**)node; \
        ((Rel16ADD0Free2C)(*(void***)h_)[0x2C / 4])(h_, arg); \
    } while (0)

static void Rel16ADD0FreeChain(Rel16ADD0Node* wrap) {
    Rel16ADD0Node* mid = (Rel16ADD0Node*)wrap->f4;
    Rel16ADD0Node* inner = (Rel16ADD0Node*)mid->f4;
    if (inner != 0) {
        REL16ADD0_FREE2C(inner, inner->f4);
    }
    REL16ADD0_FREE2C(inner, inner);
    REL16ADD0_FREE2C(mid, mid);
    REL16ADD0_FREE2C(wrap, wrap);
}

extern "C" void* fn_1_16ADD0(Rel16ADD0Obj* self, s16 arg1) {
    void* holder;
    if (self != 0) {
        if (self->f20 != 0) {
            ((Rel16ADD0Free2C)(*(void***)self->f38)[0x2C / 4])(self->f38, self->f44);
            Rel16ADD0FreeChain(self->f40);
            Rel16ADD0FreeChain(self->f3C);
        }
        holder = *(void**)((char*)self + 4);
        ((Rel16ADD0SlotC)(*(void***)((char*)holder + 4))[0xC / 4])(holder);
        if ((char*)self + 0x24 != 0) {
            self->f24 = &lbl_1_data_AAC0;
            if ((char*)self + 0x24 != 0) {
                self->f24 = &lbl_1_data_BE0;
                if ((char*)self + 0x24 != 0) {
                    self->f24 = &lbl_1_data_C10;
                }
            }
        }
        if (arg1 > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
