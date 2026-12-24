// main_rel unit .text 0x77200-0x77260
// Constructor: stores arg at +0, builds the sub-object at +4 (fn_1_AE7C0),
// sets the vtable table pointer at +0xC and clears the flag/word fields.

typedef signed long s32;
typedef unsigned char u8;

extern "C" void fn_1_AE7C0(void* p);
extern "C" char lbl_1_data_E790[];

extern "C" void* fn_1_77200(void* self, void* arg) {
    *(void**)self = arg;
    fn_1_AE7C0((char*)self + 0x4);
    char* tbl = lbl_1_data_E790;
    *(char**)((char*)self + 0xC) = tbl;
    *(char**)((char*)self + 0x4) = tbl + 0x8;
    *(u8*)((char*)self + 0x10) = 0;
    *(s32*)((char*)self + 0x1C) = 0;
    *(s32*)((char*)self + 0x24) = 0;
    *(s32*)((char*)self + 0x28) = 0;
    return self;
}
