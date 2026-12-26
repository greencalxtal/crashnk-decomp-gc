// REL unit .text 0x1A5F98..0x1A6088 (head of auto/tu_1a5f98): constructor of
// the object at self. It chains four base constructors (each installing its
// vtable at +0), then initialises two identical member blocks: a float vector
// at +0x2C..+0x40 from lbl_1_rodata_17098, two handles set to -0x7BA at
// +0x48/+0x50 and +0x5C/+0x64/+0x6C/+0x74, -1 at +0x18/+0x44, a zero byte at
// +0x1C and zero words at +0x04/+0x08/+0x58.

extern "C" {
extern char lbl_1_data_24810[];
extern char lbl_1_data_24848[];
extern char lbl_1_data_24C00[];
extern char lbl_1_data_24B90[];
extern float lbl_1_rodata_17098;

void* fn_1_1A5F98(char* self) {
    float f = lbl_1_rodata_17098;
    *(void**)self = lbl_1_data_24810;
    *(int*)(self + 0x04) = 0;
    *(void**)self = lbl_1_data_24848;
    *(int*)(self + 0x08) = 0;
    *(int*)(self + 0x18) = -1;
    *(void**)self = lbl_1_data_24C00;
    *(int*)(self + 0x48) = -0x7BA;
    *(int*)(self + 0x50) = -0x7BA;
    *(int*)(self + 0x48) = -0x7BA;
    *(int*)(self + 0x50) = -0x7BA;
    *(char*)(self + 0x1C) = 0;
    *(float*)(self + 0x2C) = f;
    *(float*)(self + 0x30) = f;
    *(float*)(self + 0x34) = f;
    *(float*)(self + 0x38) = f;
    *(float*)(self + 0x3C) = f;
    *(int*)(self + 0x48) = -0x7BA;
    *(int*)(self + 0x50) = -0x7BA;
    *(float*)(self + 0x40) = f;
    *(int*)(self + 0x44) = -1;
    *(int*)(self + 0x58) = 0;
    *(void**)self = lbl_1_data_24B90;
    *(int*)(self + 0x5C) = -0x7BA;
    *(int*)(self + 0x64) = -0x7BA;
    *(int*)(self + 0x5C) = -0x7BA;
    *(int*)(self + 0x64) = -0x7BA;
    *(int*)(self + 0x6C) = -0x7BA;
    *(int*)(self + 0x74) = -0x7BA;
    *(int*)(self + 0x6C) = -0x7BA;
    *(int*)(self + 0x74) = -0x7BA;
    *(char*)(self + 0x1C) = 0;
    *(float*)(self + 0x2C) = f;
    *(float*)(self + 0x30) = f;
    *(float*)(self + 0x34) = f;
    *(float*)(self + 0x38) = f;
    *(float*)(self + 0x3C) = f;
    *(int*)(self + 0x48) = -0x7BA;
    *(int*)(self + 0x50) = -0x7BA;
    *(float*)(self + 0x40) = f;
    *(int*)(self + 0x44) = -1;
    *(int*)(self + 0x58) = 0;
    *(int*)(self + 0x5C) = -0x7BA;
    *(int*)(self + 0x64) = -0x7BA;
    *(int*)(self + 0x6C) = -0x7BA;
    *(int*)(self + 0x74) = -0x7BA;
    return self;
}
}
