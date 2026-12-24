// main_rel unit .text 0x29A18-0x29A54
// Event constructor (vtable lbl_1_data_3610, type 2): allocator, slot at +0x0C, value at +0x10.
// Returns the object it was given.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

extern char lbl_1_data_1D70[];
extern char lbl_1_data_362C[];
extern char lbl_1_data_3610[];

struct Ev {
    void* allocator;  // 0x00
    void* vtable;     // 0x04
    u16 type;         // 0x08
    u8 pad0a[2];
    u32 w0c;          // 0x0C
    u32 w10;          // 0x10
};

extern "C" void* fn_1_29A18(void* mem, void* allocator, u32 slot, u32 value) {
    Ev* self = (Ev*)mem;
    self->allocator = allocator;
    self->vtable = lbl_1_data_1D70;
    self->type = 2;
    self->vtable = lbl_1_data_362C;
    self->w0c = slot;
    self->vtable = lbl_1_data_3610;
    self->w10 = value;
    return mem;
}
