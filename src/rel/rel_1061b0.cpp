// REL unit .text 0x1061B0..0x1061FC (inside auto/tu_1061b0): constructor of a
// transform-like object: vtable, owner, id, position/scale floats. The scale
// constant is the shared rodata float, not a literal of this unit.

extern "C" {
extern char lbl_1_data_15D40[];
extern float lbl_1_rodata_15E58;

void* fn_1_1061B0(char* self, int owner, float x, float y, float z) {
    float scale = lbl_1_rodata_15E58;
    *(void**)self = lbl_1_data_15D40;
    *(int*)(self + 4) = owner;
    *(int*)(self + 8) = -1;
    *(float*)(self + 0xC) = x;
    *(float*)(self + 0x10) = scale * y;
    *(float*)(self + 0x14) = scale * z;
    *(float*)(self + 0x18) = x;
    *(int*)(self + 0x1C) = 1;
    *(int*)(self + 0x20) = 0;
    return self;
}
}
