// REL unit .text 0x6C4C0..0x6C5CC (inside auto/tu_06c4c0): mode-1 tracks the
// position of self->0+0x64 and submits it when it moved more than 1.0 from the
// cached one; mode-2 copies it into the object at self->0x2C.

extern "C" {
extern float lbl_1_rodata_14870;
void fn_800A6EFC(void*, float*);
void fn_1_1D8A30(void*, float*, int);

void fn_1_6C4C0(char* self) {
    switch (*(int*)(self + 0x28)) {
    case 1: {
        float v[3];
        fn_800A6EFC((char*)*(void**)self + 0x64, v);
        if (*(unsigned char*)(self + 0x30) != 0) {
            float dx = v[0] - *(float*)(self + 0x34);
            float dy = v[1] - *(float*)(self + 0x38);
            float dz = v[2] - *(float*)(self + 0x3C);
            float d2 = dx * dx + dy * dy + dz * dz;
            if (d2 <= lbl_1_rodata_14870)
                return;
        }
        fn_1_1D8A30(*(void**)self, v, 1);
        *(unsigned char*)(self + 0x30) = 1;
        *(float*)(self + 0x34) = v[0];
        *(float*)(self + 0x38) = v[1];
        *(float*)(self + 0x3C) = v[2];
        break;
    }
    case 2: {
        float v[3];
        fn_800A6EFC((char*)*(void**)self + 0x64, v);
        char* o = *(char**)(self + 0x2C);
        *(float*)(o + 0x24) = v[0];
        *(float*)(o + 0x28) = v[1];
        *(float*)(o + 0x2C) = v[2];
        break;
    }
    }
}
}
