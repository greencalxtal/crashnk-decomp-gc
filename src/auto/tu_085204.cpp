// REL unit .text 0x85204..0x855EC (inside auto/tu_085204): registers
// the CSV named by lbl_1_data_F024+0 (fn_1_85204) and loads it
// (fn_1_8526C). The reader is opened on lbl_1_data_F020+4; the four
// comparison strings for the mode column sit at F020+0x2C/+0x38/+0x40/
// +0x48. The object at +0 is the allocator: slot 0x1C takes a byte
// count and slot 0x20 takes (bytes, 4). Records in the +0x14 array
// are 0x10 bytes: +0/+4 words, +8 mode byte, +0xC mode value.
// Read from retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_085204.s):
//  - fn_1_8526C's first fn_1_179780 call keeps the reader returned by
//    fn_1_6EE4 in r3 (rows 1, cols 0 then 1).
//  - The +0x24 result is the slot-0x1C call on the +0 object with
//    0xC, replaced by fn_1_83F34(new object, allocator, count) when non-zero.
//  - Teardown matches fn_1_84EE0: fn_1_179630(reader, -1), then slot
//    0x2C on *(reader) with the reader as argument.
//
// Names are local placeholders: only offsets and call targets are
// verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef int (*Slot1CFn)(void*, s32);
typedef void* (*Slot20Fn)(void*, s32, s32);
typedef void (*Slot2CFn)(void*, void*);

struct VTable {
    void* slots[16];    // raw slots by byte offset / 4
};

struct AllocObj {
    VTable* vtable;     // 0x00
};

struct Reader {
    AllocObj* first;    // 0x00
};

struct Obj {
    AllocObj* alloc;            // 0x00
    unsigned char pad4[4];      // 0x04
    unsigned char pad8[4];      // 0x08
    float* floats0C;            // 0x0C
    float* floats10;            // 0x10
    u8* records14;              // 0x14
    float* floats18;            // 0x18
    unsigned char pad1C[4];     // 0x1C float bits live here
    s32 count;                  // 0x20
    s32 field24;                // 0x24
};

extern "C" {
extern void* lbl_1_bss_E78;
extern char lbl_1_data_F020[];
extern char lbl_1_data_F024[];
void fn_1_6DD8(void* g, char* name, s32 arg, s32 a4, s32 a5, s32 a6, s32 a7,
               s32 a8, s32 a9);
void* fn_1_6EE4(void* g, char* name);
s32 fn_1_179780(void* reader, s32 row, s32 col);
void fn_1_179B38(void* reader, s32 row, s32 col, char* out, s32 size);
float fn_1_1798B0(void* reader, s32 row, s32 col);
void fn_1_179630(void* reader, s32 flags);
s32 fn_1_83F34(s32 obj, void* alloc, s32 count);
s32 fn_1_81224(char* s, void* p14, s32 v);
s32 fn_1_812AC(char* s);
s32 fn_8003D81C(char* a, char* b);
}

extern "C" void fn_1_85204(Obj* self, s32 arg) {
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_F024, arg, 0, 0, 0, 0, 0, 0);
    *(u8*)((u8*)self + 8) = 1;
}

extern "C" void fn_1_8526C(Obj* self) {
    char buf[0x20];
    Reader* reader = (Reader*)fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_F020 + 4);
    self->count = fn_1_179780(reader, 1, 0);
    s32 rowA = fn_1_179780(reader, 1, 1) - 1;
    s32 rowB = fn_1_179780(reader, 2, 1) - 1;
    s32 rowC = fn_1_179780(reader, 3, 1) - 1;
    AllocObj* alloc = self->alloc;
    s32 result = ((Slot1CFn)alloc->vtable->slots[7])(alloc, 0xC);
    if (result != 0) {
        result = fn_1_83F34(result, alloc, self->count);
    }
    self->field24 = result;
    self->floats0C = (float*)((Slot20Fn)alloc->vtable->slots[8])(
        alloc, self->count * 4, 4);
    self->floats10 = (float*)((Slot20Fn)alloc->vtable->slots[8])(
        alloc, self->count * 4, 4);
    self->records14 = (u8*)((Slot1CFn)alloc->vtable->slots[7])(
        alloc, self->count * 0x10);
    self->floats18 = (float*)((Slot20Fn)alloc->vtable->slots[8])(
        alloc, self->count << 5, 4);
    for (s32 i = 0; i < self->count; i++) {
        u8* rec = self->records14 + i * 0x10;
        s32 row = rowA + i;
        fn_1_179B38(reader, row, 1, buf, 0x20);
        if (fn_8003D81C(buf, lbl_1_data_F020 + 0x2C) == 0) {
            rec[8] = 1;
            *(s32*)(rec + 0xC) = 1;
        } else if (fn_8003D81C(buf, lbl_1_data_F020 + 0x38) == 0) {
            rec[8] = 1;
            *(s32*)(rec + 0xC) = 0;
        } else if (fn_8003D81C(buf, lbl_1_data_F020 + 0x40) == 0) {
            rec[8] = 1;
            *(s32*)(rec + 0xC) = 2;
        } else if (fn_8003D81C(buf, lbl_1_data_F020 + 0x48) == 0) {
            rec[8] = 1;
            *(s32*)(rec + 0xC) = 3;
        } else {
            rec[8] = 0;
            *(s32*)(rec + 0xC) = -1;
            *(s32*)rec = fn_1_81224(buf, self->records14, -1);
        }
        fn_1_179B38(reader, row, 2, buf, 0x20);
        *(s32*)(rec + 4) = fn_1_812AC(buf);
        s32 row2 = rowC + i;
        self->floats0C[i] = fn_1_1798B0(reader, row2, 2);
        self->floats10[i] = fn_1_1798B0(reader, row2, 3);
        for (s32 k = 0; k < 8; k++) {
            self->floats18[i * 8 + k] = fn_1_1798B0(reader, rowB + i, k + 2);
        }
    }
    *(float*)((u8*)self + 0x1C) = self->floats10[0];
    fn_1_179630(reader, -1);
    ((Slot2CFn)reader->first->vtable->slots[11])(reader->first, reader);
    *(u8*)((u8*)self + 9) = 1;
}
