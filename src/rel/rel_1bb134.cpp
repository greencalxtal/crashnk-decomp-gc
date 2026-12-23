// main_rel unit .text 0x1BB04C-0x1BB1E8: the string table loaded by
// fn_1_1BAD6C: release and lookup.

typedef unsigned int u32;
typedef int s32;

struct Array {
    int capacity;           // 0x00
    void* data;             // 0x04
    void* vtbl;             // 0x08
    int kind;               // 0x0C
    int count;              // 0x10
};

struct GameState {
    char pad00[0x60];
    int mode;               // 0x60
};

extern "C" {
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
char* fn_1_9F40(const char* file, s32 id);
extern GameState* lbl_1_bss_28B0;
extern Array* lbl_1_bss_4DFEC;
extern char* lbl_1_bss_4DFF0[];     // [0] string pool, [1] its size
extern const char lbl_1_data_254C8[];   // "ldict.dct"
extern const char lbl_1_data_254D4[];   // "introdct.dct"
extern char lbl_1_data_254E4[];
extern char lbl_1_data_254F4[];
}

extern "C" void fn_1_1BB04C();

// Ids with the top bit set index the loaded table, the others the dictionary file.
extern "C" char* fn_1_1BB134(u32 id) {
    if ((id >> 31) == 0) {
        if (lbl_1_bss_28B0->mode != 10 && lbl_1_bss_28B0->mode != 11) {
            return fn_1_9F40(lbl_1_data_254C8, id);
        }
        return fn_1_9F40(lbl_1_data_254D4, id);
    }
    int i = id & 0x7FFFFFFF;
    Array* a = lbl_1_bss_4DFEC;
    int* offset;
    if (i >= 0 && i < a->count) {
        offset = (int*)a->data + i;
    } else {
        offset = 0;
    }
    return lbl_1_bss_4DFF0[0] + *offset;
}
