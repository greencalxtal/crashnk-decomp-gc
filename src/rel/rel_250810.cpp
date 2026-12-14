// REL unit .text 0x250810..0x250888: if arg1's hash
// (fn_1_2526B8) matches "RBCollection" (lbl_1_rodata_192B0),
// allocates 0x114 through fn_1_236D64), stores the size at
// +4, constructs it with fn_1_250074(made, arg2) when
// non-null and returns it; otherwise returns null.

typedef unsigned char u8;
typedef signed int s32;

extern char lbl_1_rodata_192B0[];

extern "C" {
void* fn_1_250810(void* arg0, void* arg1, void* arg2);
u8 fn_1_2526B8(void* self, char* str);
void* fn_1_236D64(int size, int align);
void* fn_1_250074(void* self, void* arg);
}

extern "C" void* fn_1_250810(void* arg0, void* arg1, void* arg2) {
    if (fn_1_2526B8(arg1, lbl_1_rodata_192B0) != 0) {
        char* made = (char*)fn_1_236D64(0x114, 0x1A);
        *(s32*)(made + 4) = 0x114;
        if (made != 0) {
            made = (char*)fn_1_250074(made, arg2);
        }
        return made;
    }
    return 0;
}
