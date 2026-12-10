// REL unit .text 0x17934C..0x1795A0 (carved from auto/tu_17934c).
//
// A 2D element table over an allocator interface:
//   fn_1_17934C  (re)allocates the storage for a rows x columns table of
//                4-byte elements plus a caller extra, writes the magic tag at
//                the head and sets the element/end cursors
//   fn_1_17942C  re-initialises the cursors over existing storage
//   fn_1_17946C  attaches existing storage and derives the cursors from its
//                header (count at +8, stride at +0xC)
//   fn_1_17951C  resizes through the allocator and re-derives the cursors
//
// The allocator is reached through vtable slots 0x1C (allocate),
// 0x28 (resize) and 0x2C (release) of the object at self+0.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_17934c.s); names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

// The allocator interface: the used slots are 0x1C, 0x28 and 0x2C.
struct Allocator {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10();                      // slots 0..4
    virtual void* alloc(u32 size);           // slot 5: 0x1C
    virtual void v18(); virtual void v1C();   // slots 6, 7
    virtual void* resize(void* p, u32 size); // slot 8: 0x28
    virtual void release(void* p);           // slot 9: 0x2C
};

struct Header {
    u32 magic;  // 0x00
    u32 pad04;  // 0x04
    u32 count;  // 0x08
    u32 stride; // 0x0C
};

struct Table {
    Allocator* owner; // 0x00
    u8* data;         // 0x04
    u32 size;         // 0x08
    Header* begin;    // 0x0C
    u8* elements;     // 0x10
    u8* end;          // 0x14
};

extern "C" u32 lbl_1_data_1E2B8;

extern "C" void fn_1_17934C(Table* self, s32 rows, s32 columns, s32 extra) {
    u32 rowBytes;

    if (self->data != 0)
        self->owner->release(self->data);
    self->data = 0;
    self->begin = 0;
    self->elements = 0;
    self->end = 0;
    self->size = 0;
    rowBytes = columns * (rows * 4);
    self->size = rowBytes + extra + rows * columns + 0x10;
    self->data = (u8*)self->owner->alloc(self->size);
    self->begin = (Header*)self->data;
    self->begin->magic = lbl_1_data_1E2B8;
    self->elements = self->data + 0x10;
    self->end = self->data + rowBytes + 0x10;
}

extern "C" void fn_1_17942C(Table* self, s32 rows, s32 columns) {
    self->begin = (Header*)self->data;
    self->begin->magic = lbl_1_data_1E2B8;
    self->elements = self->data + 0x10;
    self->end = self->data + columns * (rows * 4) + 0x10;
}

extern "C" void fn_1_17946C(Table* self, u8* data, u32 size) {
    Header* header;

    if (self->data != 0)
        self->owner->release(self->data);
    self->data = 0;
    self->begin = 0;
    self->elements = 0;
    self->end = 0;
    self->size = 0;
    self->size = size;
    self->data = data;
    self->begin = (Header*)self->data;
    self->elements = self->data + 0x10;
    header = self->begin;
    self->end = self->data + header->count * (header->stride * 4) + 0x10;
}

extern "C" void fn_1_17951C(Table* self, u32 size) {
    Header* header;

    self->size = size;
    self->data = (u8*)self->owner->resize(self->data, self->size);
    self->begin = (Header*)self->data;
    self->elements = self->data + 0x10;
    header = self->begin;
    self->end = self->data + header->count * (header->stride * 4) + 0x10;
}
