// main_rel unit .text 0x2A1E0-0x2A21C
// Constructor of an event-style object (vtable lbl_1_data_3660, type 3, byte flag at +0x0C).

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

extern char lbl_1_data_1D70[];
extern char lbl_1_data_1D54[];
extern char lbl_1_data_3660[];

struct Ev {
    void* allocator;  // 0x00
    void* vtable;     // 0x04
    u16 type;         // 0x08
    u8 pad0a[2];
    u32 w0c;          // 0x0C
    u32 w10;          // 0x10
};

extern "C" void* fn_1_2A1E0(Ev* self, void* allocator) {
    self->allocator = allocator;
    self->vtable = lbl_1_data_1D70;
    self->type = 3;
    self->vtable = lbl_1_data_1D54;
    self->vtable = lbl_1_data_3660;
    *((u8*)self + 0xc) = 0;
    return self;
}
