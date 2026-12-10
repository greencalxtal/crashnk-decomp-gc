// REL unit .text 0x179CDC..0x179E94 (carved from auto/tu_1796b4).
//
// Tagged-value read with validity: like fn_1_179780 it looks up one element of
// the table at self+4 (same row * width + column indexing and tag byte), but
// returns whether the value is non-zero and reports validity through arg3:
// tags 0/unknown are invalid, tag 5 compares the string value with the two
// names at lbl_1_data_1E2C0+0x14 (true) and +0x1C (false), any other string is
// invalid. arg3 may be null.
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

extern "C" u32 lbl_1_data_1E2C0;
extern "C" int fn_8003D81C(const char*, const char*);
extern "C" void* memcpy(void*, const void*, unsigned long);

extern "C" int fn_1_179CDC(Reader* self, int row, int column, u8* valid) {
    int result = 0;
    int ok = 0;
    Table* table = self->table;
    if (table != 0 && lbl_1_data_1E2C0 == table->type->type) {
        ok = 1;
        u32 element = table->elements[row * table->type->width + column];
        u8 tag = element >> 24;
        u8* value = table->values + (element & 0xFFFFFF);
        switch (tag) {
        case 1:
            result = *(s8*)value != 0;
            break;
        case 2: {
            s16 v;
            memcpy(&v, value, 2);
            result = v != 0;
            break;
        }
        case 3: {
            s32 v;
            memcpy(&v, value, 4);
            result = v != 0;
            break;
        }
        case 4: {
            float f;
            memcpy(&f, value, 4);
            result = f != 0.0f;
            break;
        }
        case 5:
            if (fn_8003D81C((char*)value, (char*)&lbl_1_data_1E2C0 + 0x14) == 0)
                result = 1;
            else if (fn_8003D81C((char*)value, (char*)&lbl_1_data_1E2C0 + 0x1C) != 0)
                ok = 0;
            break;
        default:
            ok = 0;
            break;
        }
    }
    if (valid != 0)
        *valid = ok;
    return result;
}
