// main_rel unit .text 0x29130-0x2916C
// Constructor of the record (allocator, vtable lbl_1_data_35E0, flag, index).
// The vtable stores of the inlined base constructors are kept in retail order (dead, overwritten).

typedef unsigned char u8;
typedef unsigned long u32;

extern char lbl_1_data_35B8[];
extern char lbl_1_data_35C8[];
extern char lbl_1_data_35E0[];

struct Rec {
    void* allocator;  // 0x00
    void* vtable;     // 0x04
    u8 b08;           // 0x08
    u8 pad09[3];
    u32 w0c;          // 0x0C
    u32 idx;          // 0x10
    u8 ok14;          // 0x14
    u8 ok15;          // 0x15
};

extern "C" void* fn_1_29130(Rec* self, void* allocator, u32 idx) {
    self->allocator = allocator;
    self->vtable = lbl_1_data_35B8;
    self->vtable = lbl_1_data_35C8;
    self->b08 = 1;
    self->w0c = 1;
    self->vtable = lbl_1_data_35E0;
    self->idx = idx;
    return self;
}
