// REL unit .text 0x1A0B04..0x1A0D28:
//   fn_1_1A0B04(arg0): reads a count and then that many 0x10-byte keys
//     from the cursor at arg0+0xC; for each key finds the entry in the
//     global container at lbl_1_bss_4B0A0 whose name strcmp-matches,
//     swaps it with the entry at the key index (through an 8-byte
//     fn_1_1B8E40 allocation released by fn_1_1B8EB8) and ANDs the
//     per-key found flag into the result. Returns the result.
//   fn_1_1A0CB8(arg0, arg1): the global container entry at arg0 (0 when
//     out of range or null) has its +4 function pointer called with
//     arg1; 0 when there is no entry.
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
void* memcpy(void* dst, const void* src, int n);
void* fn_1_1B8E40(s32 size);
void fn_1_1B8EB8(void* p);
}

typedef s32 (*EntryFn)(void* arg);

struct Entry {
    char* name;   // 0x00
    EntryFn fn;   // 0x04
};

struct Container {
    u32 pad0;
    Entry* array;  // 0x04
    u8 pad8[8];
    s32 count;     // 0x10
};

extern "C" {
extern Container* lbl_1_bss_4B0A0;
}

struct Reader {
    u8 pad0[0xC];
    char* cursor;  // 0x0C
};

extern "C" s32 fn_1_1A0B04(Reader* arg0) {
    s32 count;
    memcpy(&count, arg0->cursor, 4);
    arg0->cursor += 4;
    s32 result = 1;
    for (s32 i = 0; i < count; i++) {
        char key[0x10];
        memcpy(key, arg0->cursor, 0x10);
        arg0->cursor += 0x10;
        u8 found = 0;
        Container* g = lbl_1_bss_4B0A0;
        for (s32 j = 0; j < g->count; j++) {
            if (strcmp(g->array[j].name, key) == 0) {
                if ((j >= 0) && (j < g->count) && (i >= 0) && (i < g->count)) {
                    if (j != i) {
                        Entry* tmp = (Entry*)fn_1_1B8E40(8);
                        memcpy(tmp, &g->array[j], 8);
                        memcpy(&g->array[j], &g->array[i], 8);
                        memcpy(&g->array[i], tmp, 8);
                        fn_1_1B8EB8(tmp);
                    }
                    found = 1;
                }
                break;
            }
        }
        result = result & found;
    }
    return result;
}

extern "C" s32 fn_1_1A0CB8(s32 arg0, void* arg1) {
    Container* g = lbl_1_bss_4B0A0;
    Entry* entry;
    if ((arg0 >= 0) && (arg0 < g->count)) {
        entry = &g->array[arg0];
    } else {
        entry = 0;
    }
    if (entry == 0) {
        return 0;
    }
    return entry->fn(arg1);
}
