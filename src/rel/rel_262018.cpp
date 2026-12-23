// REL unit .text 0x262018..0x262208: builds the eight
// corners of the box at arg0 (bit-selected min/max
// fields +0x0/+0x10, +0x4/+0x14, +0x8/+0x18), calls
// fn_1_2F1E90(arg1,&corner) for each, resets the box
// to +/-lbl_1_bss_66B14 (w components from the ambient
// float), then expands min/max over the stored corners
// in pairs.

typedef signed int s32;
typedef float f32;

extern float lbl_1_bss_66B14;

extern "C" {
void fn_1_262018(void* arg0, void* arg1, f32 ambient);
void fn_1_2F1E90(void* self, void* corner);
}

extern "C" void fn_1_262018(void* arg0_, void* arg1, f32 ambient) {
    char* arg0 = (char*)arg0_;
    f32 corners[8][4];
    for (s32 i = 0; i < 8; i++) {
        corners[i][0] = (i & 1) ? *(f32*)(arg0 + 0) : *(f32*)(arg0 + 0x10);
        corners[i][1] = (i & 2) ? *(f32*)(arg0 + 4) : *(f32*)(arg0 + 0x14);
        corners[i][2] = (i & 4) ? *(f32*)(arg0 + 8) : *(f32*)(arg0 + 0x18);
        fn_1_2F1E90(arg1, corners[i]);
    }
    f32 extreme = lbl_1_bss_66B14;
    *(f32*)(arg0 + 0) = extreme;
    *(f32*)(arg0 + 4) = extreme;
    *(f32*)(arg0 + 8) = extreme;
    *(f32*)(arg0 + 0xC) = ambient;
    *(f32*)(arg0 + 0x10) = -extreme;
    *(f32*)(arg0 + 0x14) = -extreme;
    *(f32*)(arg0 + 0x18) = -extreme;
    *(f32*)(arg0 + 0x1C) = ambient;
    for (s32 k = 0; k < 4; k++) {
        for (s32 j = 0; j < 2; j++) {
            f32* corner = corners[k * 2 + j];
            if (corner[0] < *(f32*)(arg0 + 0)) {
                *(f32*)(arg0 + 0) = corner[0];
            }
            if (corner[1] < *(f32*)(arg0 + 4)) {
                *(f32*)(arg0 + 4) = corner[1];
            }
            if (corner[2] < *(f32*)(arg0 + 8)) {
                *(f32*)(arg0 + 8) = corner[2];
            }
            if (corner[0] > *(f32*)(arg0 + 0x10)) {
                *(f32*)(arg0 + 0x10) = corner[0];
            }
            if (corner[1] > *(f32*)(arg0 + 0x14)) {
                *(f32*)(arg0 + 0x14) = corner[1];
            }
            if (corner[2] > *(f32*)(arg0 + 0x18)) {
                *(f32*)(arg0 + 0x18) = corner[2];
            }
        }
    }
}
