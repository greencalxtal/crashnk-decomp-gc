// REL unit .text 0x8D54..0x8F94 (carved from auto/tu_008d54).
//
// Four functions:
//   fn_1_8D54  returns 1 unless lbl_1_data_1B38 is 1 or 2 (out-of-range test).
//   fn_1_8D8C  computes the same flag, gets the object at *(lbl_1_bss_730+0x54)
//              through fn_1_136A10 and calls its vtable slot +0x1C with the
//              argument; the callee's r3 is returned unchanged.
//   fn_1_8E10  same as fn_1_8D8C with vtable slot +0x2C.
//   fn_1_8E94  looks a path up in three 0x80-entry node tables (lbl_1_bss_1520,
//              0x200 bytes apart, counts in lbl_1_data_1B2C, enable bytes in
//              lbl_1_data_1B4C). A node matches when strcmp(path, node+0) (the
//              flag from fn_1_9140 nonzero) or strcmp(path, node+4) (flag zero)
//              is zero; the node pointer is returned, NULL when none matches.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_008d54.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

typedef struct TableNode {
    const char* name0;
    const char* name4;
} TableNode;

typedef int (*VMethod)(void* self, void* arg);

extern "C" {
extern int lbl_1_data_1B38;
extern int lbl_1_data_1B2C[];
extern u8 lbl_1_data_1B4C[];
extern u8 lbl_1_bss_1520[];
extern void* lbl_1_bss_730;

void* fn_1_136A10(void*, int);
int fn_1_9140(char* path);
int strcmp(const char* a, const char* b);

int fn_1_8D54(void) {
    int v = lbl_1_data_1B38;
    if (v == 0)
        return 1;
    if (v < 0)
        return 1;
    if (v < 3)
        return 0;
    return 1;
}

int fn_1_8D8C(void* a) {
    int v = lbl_1_data_1B38;
    int flag;
    if (v == 0)
        flag = 1;
    else if (v < 0)
        flag = 1;
    else if (v >= 3)
        flag = 1;
    else
        flag = 0;

    void* alloc = *(void**)((u8*)lbl_1_bss_730 + 0x54);
    void* obj = fn_1_136A10(alloc, flag);
    VMethod m = *(VMethod*)(*(u8**)obj + 0x1C);
    return m(obj, a);
}

int fn_1_8E10(void* a) {
    int v = lbl_1_data_1B38;
    int flag;
    if (v == 0)
        flag = 1;
    else if (v < 0)
        flag = 1;
    else if (v >= 3)
        flag = 1;
    else
        flag = 0;

    void* alloc = *(void**)((u8*)lbl_1_bss_730 + 0x54);
    void* obj = fn_1_136A10(alloc, flag);
    VMethod m = *(VMethod*)(*(u8**)obj + 0x2C);
    return m(obj, a);
}

TableNode* fn_1_8E94(char* path) {
    int sel = fn_1_9140(path);
    u8 useName0 = (u8)sel;

    for (int i = 0; i < 3; i++) {
        if (lbl_1_data_1B4C[i] == 0)
            continue;

        TableNode** tab = (TableNode**)(lbl_1_bss_1520 + i * 0x200);
        for (int j = 0; j < lbl_1_data_1B2C[i]; j++) {
            const char* key = useName0 ? tab[j]->name0 : tab[j]->name4;
            if (strcmp(path, key) == 0)
                return tab[j];
        }
    }
    return 0;
}
}
