// REL unit .text 0x6FE4..0x7100 (splits_rel.txt: rel/rel_6fe4.cpp, 284 B).
// The task card gives 0x70E0, but retail bytes at 0x6FE4 are this function
// (stwu r1 prologue, _savegpr_28 .. _restgpr_28 epilogue, blr at +0x118).
//
// fn_1_6FE4(a, b) is a sort comparator over entries whose name string sits at
// offset 0 and whose type word sits at +0x48 (type 9 = no entry). Entries whose
// name contains "gfx/track" (lbl_1_data_1960) sort after the others; otherwise
// the names compare with strcmp, and typed entries sort before type-9 ones.
//
// Retail callees (REL relocations, module 0): strstr @ 0x8007C700, strcmp @
// 0x8007CA30. The string "gfx/track" is REL section 7 + 0x1960 (lbl_1_data_1960).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" int strcmp(const char* a, const char* b);
extern "C" char* strstr(const char* s, const char* sub);

// "gfx/track" literal, REL section 7 + 0x1960.
extern char lbl_1_data_1960[];

#define ENTRY_TYPE(p) (*(int*)((char*)(p) + 0x48))

extern "C" int fn_1_6FE4(const char* a, const char* b) {
    u8 fa = 0;
    if (ENTRY_TYPE(a) != 9 && strstr(a, lbl_1_data_1960) != 0)
        fa = 1;
    u8 fb = 0;
    if (ENTRY_TYPE(b) != 9 && strstr(b, lbl_1_data_1960) != 0)
        fb = 1;

    if (fa && !fb)
        return -1;
    if (!fa && fb)
        return 1;
    if (ENTRY_TYPE(a) != 9 && ENTRY_TYPE(b) != 9)
        return strcmp(a, b);
    if (ENTRY_TYPE(a) != 9 && ENTRY_TYPE(b) == 9)
        return -1;
    if (ENTRY_TYPE(a) == 9 && ENTRY_TYPE(b) != 9)
        return 1;
    return 0;
}
