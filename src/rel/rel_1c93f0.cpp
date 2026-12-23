// REL unit .text 0x1C93F0..0x1C9600: swaps the current selection held in
// lbl_1_bss_4F7C8 (fn_1_1C93F0, 528 B). Carved from auto/tu_1c93f0.cpp.
//
// The reader comes from fn_1_6EE4(lbl_1_bss_E78, "..."). Its entry is looked
// up by name and checked with fn_8005A5AC, then its +0x14 sub-entry is
// looked up the same way. Both get a reference (+4 count, low 23 bits decide
// the release). The previous selection is dropped and replaced. Returns 1 when
// a new selection was made, 0 otherwise.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef signed long s32;
typedef unsigned char u8;

extern "C" {
extern void* lbl_1_bss_E78;      // reader owner (pointer variable)
extern void* lbl_1_bss_4F7C8;    // current selection (pointer variable)
extern char lbl_1_data_26498[];  // reader name
extern char lbl_1_data_264AC[];  // entry name
extern void* lbl_802336C4;       // meta field slot (pointer variable)
extern void* lbl_802413B0;       // meta for the entry (pointer variable)
extern void* lbl_802422C8;       // meta for the sub-entry (pointer variable)

void* fn_1_6EE4(void* g, char* name);
void* fn_8005BF04(void* table, void* key, char* name);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_800590E4(void* p);
}

#define RC(o) (*(s32*)((char*)(o) + 4))

// Drops one reference; the object is freed when the low 23 bits reach zero.
static void release(void* o) {
    if (o != 0) {
        RC(o) -= 1;
        if ((RC(o) & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

extern "C" u32 fn_1_1C93F0() {
    void* reader = fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_26498);
    if (reader == 0)
        return 0;
    void* first = fn_8005BF04(reader, lbl_802336C4, lbl_1_data_264AC);
    if (first != 0 && !fn_8005A5AC(first, lbl_802413B0))
        first = 0;
    if (first != 0)
        RC(first) += 1;
    if (first == 0)
        return 0;

    void* second = *(void**)((char*)first + 0x14);
    if (second != 0 && !fn_8005A5AC(second, lbl_802422C8))
        second = 0;
    if (second != 0)
        RC(second) += 1;

    release(lbl_1_bss_4F7C8);
    lbl_1_bss_4F7C8 = second;
    release(first);
    if (second == 0)
        return 0;
    release(reader);
    return 1;
}
