// REL unit .text 0x1C9658..0x1C9874: name lookup in two pairs of tables, the
// two-word key comparator and the static init that registers the float
// limits (fn_1_1C9658 336 B, fn_1_1C97A8 84 B, fn_1_1C97FC 120 B).
// Carved from auto/tu_1c9658.cpp.
//
// fn_1_1C9658: for each of the two pairs (group A, then group B), each table
// is scanned in order; the first row whose name matches the key (fn_8003D81C
// returns 0) gives its word at +0. A nonzero word is the result. Rows are 0x14
// bytes, with the name at +4 and the count at table +0x10.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef signed long s32;
typedef unsigned char u8;

extern "C" {
extern void* lbl_1_data_2642C[];   // group A: two table pointers
extern void* lbl_1_data_26434[];   // group B: two table pointers
extern char lbl_1_bss_4F1B8[];     // state block
extern float __float_epsilon;
extern float __float_max;
extern float __float_min;
void fn_1_E6C80();
void __register_global_object(void* object, void (*dtor)(), void* node);
s32 fn_8003D81C(const char* a, const char* b);
int strcmp(const char* a, const char* b);
}

struct Row {
    u32 value;     // 0x00
    char name[16]; // 0x04
};                 // stride 0x14

struct Table {
    u32 _00;       // 0x00
    Row* rows;     // 0x04
    u32 _08[2];    // 0x08
    s32 count;     // 0x10
};

// First row whose name matches the key, as its word at +0. 0 when none does.
static u32 searchTable(Table* t, const char* key) {
    if (t == 0)
        return 0;
    for (s32 i = 0; i < t->count; i++) {
        Row* row = (Row*)((char*)t->rows + i * 0x14);
        if (fn_8003D81C(row->name, key) == 0)
            return row->value;
    }
    return 0;
}

extern "C" u32 fn_1_1C9658(const char* key) {
    for (s32 k = 0; k < 2; k++) {
        u32 v = searchTable((Table*)lbl_1_data_2642C[k], key);
        if (v != 0)
            return v;
        v = searchTable((Table*)lbl_1_data_26434[k], key);
        if (v != 0)
            return v;
    }
    return 0;
}

// Equal when the leading words match, otherwise when the strings after them
// match. The first argument is unused.
extern "C" s32 fn_1_1C97A8(void* unused, void* a, void* b) {
    s32 same = 0;
    if (*(u32*)a == *(u32*)b)
        same = 1;
    else if (strcmp((char*)a + 4, (char*)b + 4) == 0)
        same = 1;
    return same;
}

// Stores the float limits in the state block and registers its destructor.
extern "C" void fn_1_1C97FC() {
    char* base = lbl_1_bss_4F1B8;
    *(float*)(base + 0x278) = __float_epsilon;
    *(float*)(base + 0x27C) = __float_max;
    *(float*)(base + 0x280) = __float_min;
    *(void**)(base + 0x610) = 0;
    __register_global_object(base + 0x610, fn_1_E6C80, base + 0x604);
}
