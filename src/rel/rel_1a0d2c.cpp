// REL unit .text 0x1A0D2C..0x1A0F14:
//   fn_1_1A0D2C(unused, a, b): strcmp(*a, *b) == 0 (the first register
//     argument is not read).
//   fn_1_1A0D5C(arg0, arg1): when arg0+0 is zero, *arg1 = arg0+4.
//     Otherwise looks arg0+4 up as an id in the table returned by
//     fn_1_1A23AC (0xC-byte entries: id, string, flag byte); a missing
//     entry or a zero flag yields *arg1 = 0x12345678. Otherwise the
//     entry string is sscanf-scanned as four ints and *arg1 packs them
//     as (v0<<24)|(v3<<16)|(v1<<8)|v2.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
int strcmp(const char* a, const char* b);
int sscanf(const char* str, const char* fmt, ...);
void* fn_1_1A23AC();
extern char lbl_1_data_24888[];
}

struct TableEntry {
    s32 id;     // 0x00
    char* str;  // 0x04
    u8 flag;    // 0x08
    u8 pad9[3];
};

struct Table {
    u32 pad0;
    TableEntry* array;  // 0x04
    u8 pad8[8];
    s32 count;          // 0x10
};

struct Obj {
    s32 f0;  // 0x00
    s32 f4;  // 0x04
};

extern "C" s32 fn_1_1A0D2C(void* unused, char** a, char** b) {
    return strcmp(*a, *b) == 0;
}

extern "C" void fn_1_1A0D5C(Obj* arg0, s32* arg1) {
    if (arg0->f0 == 0) {
        *arg1 = arg0->f4;
        return;
    }
    Table* table = (Table*)fn_1_1A23AC();
    s32 key = arg0->f4;
    u8 flag = 0;
    for (s32 i = 0; i < table->count; i++) {
        if (table->array[i].id == key) {
            flag = table->array[i].flag;
            break;
        }
    }
    if (flag == 0) {
        *arg1 = 0x12345678;
        return;
    }
    char* str = 0;
    for (s32 i = 0; i < table->count; i++) {
        if (table->array[i].id == key) {
            if (table->array[i].flag != 0) {
                str = table->array[i].str;
            }
            break;
        }
    }
    s32 v0, v1, v2, v3;
    sscanf(str, lbl_1_data_24888, &v0, &v1, &v2, &v3);
    *arg1 = (v0 << 24) | (v3 << 16) | (v1 << 8) | v2;
}
