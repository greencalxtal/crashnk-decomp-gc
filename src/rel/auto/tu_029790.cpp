// main_rel unit .text 0x29790-0x297CC
// Constructor of the record with vtable lbl_1_data_35F8 (see Rec in tu_029130.cpp).

typedef unsigned char u8;
typedef unsigned long u32;

extern char lbl_1_data_35B8[];
extern char lbl_1_data_35C8[];
extern char lbl_1_data_35F8[];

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

extern "C" void* fn_1_29790(Rec* self, void* allocator) {
    self->allocator = allocator;
    self->vtable = lbl_1_data_35B8;
    self->vtable = lbl_1_data_35C8;
    self->b08 = 2;
    self->w0c = 0;
    self->vtable = lbl_1_data_35F8;
    return self;
}
