// REL unit .text 0x1C858C..0x1C87D8 (fn_1_1C858C). Carved from auto/tu_1c858c.cpp.
//
// Tears down the two list tables lbl_1_data_26434 and lbl_1_data_2642C: each
// non-empty entry releases its elements, clears its data by mode and is freed.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern void* lbl_1_data_26434[];  // list table B, two entries
extern void* lbl_1_data_2642C[];  // list table A, two entries
extern void* lbl_1_data_264E4[];  // list vtable
extern void* lbl_1_data_264F4[];  // list vtable (intermediate)
extern void* lbl_1_data_26504[];  // list vtable (final)

void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);
void fn_800590E4(void* p);
}

#define RC(o) (*(s32*)((char*)(o) + 4))
#define PTR_AT(p, off) (*(void**)((char*)(p) + (off)))

// Drops one reference; the object is freed when the low 23 bits reach zero.
static void release(void* o) {
    if (o != 0) {
        RC(o) -= 1;
        if ((RC(o) & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

static void teardown(void** table) {
    for (s32 k = 0; k < 2; ++k) {
        void* l = table[k];
        if (l == 0)
            continue;
        // Count is read from +0x10 here (retail), elements are 0x14 apart.
        s32 n = *(s32*)((char*)l + 0x10);
        for (s32 i = 0; i < n; ++i)
            release(*(void**)((char*)PTR_AT(l, 4) + i * 0x14));

        // Retail stores 264E4, 264F4, then 26504: the last one stays.
        PTR_AT(l, 8) = (void*)lbl_1_data_264E4;
        PTR_AT(l, 8) = (void*)lbl_1_data_264F4;
        PTR_AT(l, 8) = (void*)lbl_1_data_26504;
        void* data = PTR_AT(l, 4);
        if (data != 0) {
            switch (*(s32*)((char*)l + 0xC)) {
            case 0:
                fn_1_1B8DCC(data);
                break;
            case 1:
                fn_1_1B8E20(data);
                break;
            case 2:
                fn_1_1B8EB8(data);
                break;
            }
            PTR_AT(l, 4) = 0;
        }
        *(s32*)l = 0;
        fn_1_1B8E20(l);
        table[k] = 0;
    }
}

extern "C" void fn_1_1C858C(void) {
    teardown(lbl_1_data_26434);
    teardown(lbl_1_data_2642C);
}
