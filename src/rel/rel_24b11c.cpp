// REL unit .text 0x24B11C..0x24B1C8 region (through
// fn_1_24B1C8): fn_1_24B11C serializes the marker list
// (fn_1_23FA88 MARKER_LIST with the +0x14 id, fn_1_2418B4,
// then a loop calling vtable slot +0x24 on each entry in
// the +0xF8/+0xFC array, returns fn_1_23FA04(arg1)==0);
// fn_1_24B1C8 parses it (BEGIN_MARKER peek loop: alloc
// 0x140, fn_1_24B074(made,arg0), fn_1_24AE90, append via
// fn_1_23A1C8 at FC+F8*4 with count 1; END_MARKER_LIST
// check via fn_1_252604). Arguments checked against the
// retail registers.

typedef unsigned int u32;
typedef signed int s32;

extern char lbl_1_rodata_18C0C[];
extern char lbl_1_rodata_18C18[];
extern char lbl_1_rodata_18C28[];
extern char lbl_1_rodata_18C38[];

extern "C" {
s32 fn_1_24B11C(void* arg0, void* arg1);
void fn_1_24B1C8(void* arg0, void* arg1);
void fn_1_23FA88(void* a, const char* str, void* id);
void fn_1_2418B4(void* a, void* b);
unsigned char fn_1_23FA04(void* a);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_2559BC(void* a, void* b);
unsigned char fn_1_2526B8(void* a, void* b);
unsigned char fn_1_252604(void* a, void* b);
void fn_1_2417DC(const char* msg);
void* fn_1_236D64(int size, int align);
void* fn_1_24B074(void* self, void* arg);
void fn_1_24AE90(void* a, void* b);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
}

typedef void (*MarkerFn)(void* self, void* arg1);

extern "C" s32 fn_1_24B11C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_23FA88(arg1, lbl_1_rodata_18C0C, *(void**)(arg0 + 0x14));
    fn_1_2418B4(arg0_, arg1);
    char** ptr = *(char***)(arg0 + 0xFC);
    while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                          (u32)*(s32*)(arg0 + 0xF8) * 4)) {
        char* obj = *ptr;
        ((MarkerFn*)(*(char**)obj))[9](obj, arg1);
        ptr += 1;
    }
    return fn_1_23FA04(arg1) == 0;
}

extern "C" void fn_1_24B1C8(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    while (1) {
        fn_1_2559BC(arg1, arg0 + 0xE0);
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_18C28) == 0) {
            break;
        }
        char* made = (char*)fn_1_236D64(0x140, 0x1A);
        *(s32*)(made + 4) = 0x140;
        void* res = made;
        if (made != 0) {
            res = fn_1_24B074(made, arg0_);
        }
        fn_1_24AE90(res, arg1);
        void* item = res;
        fn_1_23A1C8(arg0 + 0xF4,
                    *(char**)(arg0 + 0xFC) +
                        (u32)*(s32*)(arg0 + 0xF8) * 4,
                    1, &item);
    }
    if (fn_1_252604(arg0 + 0xE0, lbl_1_rodata_18C18) != 0) {
        fn_1_2417DC(lbl_1_rodata_18C38);
    }
}
