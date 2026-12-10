// REL unit .text 0x179780..0x1798B0 (carved from auto/tu_1796b4).
//
// Tagged-value read: when self+4 holds a table of the expected type
// (lbl_1_data_1E2C0), indexes its element array by row * width + column and
// returns the element as a signed value according to its tag byte:
// 0 none, 1 s8, 2 s16, 3 s32, 4 float -> int. Unknown tags give 0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned long u32;

struct TypeInfo {
    u32 type;   // 0x00
    u32 pad04;  // 0x04
    u32 width;  // 0x08
};

struct Table {
    u32 pad00[3];     // 0x00
    TypeInfo* type;   // 0x0C
    u32* elements;    // 0x10
    u8* values;       // 0x14
};

struct Reader {
    u32 pad00;    // 0x00
    Table* table; // 0x04
};

// One element: tag in the high byte, 24-bit offset into the value area.
union Element {
    u32 word;
    struct { u32 tag : 8; u32 offset : 24; } bits;
};

extern "C" u32 lbl_1_data_1E2C0;
extern "C" void* memcpy(void*, const void*, unsigned long);

extern "C" s32 fn_1_179780(Reader* self, int row, int column) {
    Table* table = self->table;
    if (table == 0 || table->type->type != lbl_1_data_1E2C0)
        return 0;
    Element element;
    element.word = table->elements[row * table->type->width + column];
    u8* value = table->values + element.bits.offset;
    switch (element.bits.tag) {
    case 1:
        return *(s8*)value;
    case 2: {
        s16 v;
        memcpy(&v, value, 2);
        return v;
    }
    case 3: {
        s32 v;
        memcpy(&v, value, 4);
        return v;
    }
    case 4: {
        float f;
        memcpy(&f, value, 4);
        return (s32)f;
    }
    }
    return 0;
}
