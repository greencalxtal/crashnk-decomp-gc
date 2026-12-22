// REL unit .text 0x19AC0..0x19B14 (Camera): the state at 0x14C with its timer
// at 0x150. Names are local placeholders.

typedef int s32;
typedef float f32;

#define AT(T, p, o) (*(T*)((char*)(p) + (o)))

extern "C" const f32 lbl_1_rodata_13E28; // 0.0

extern "C" void fn_1_19AC0(void* self) {
    AT(s32, self, 0x14C) = 1;
    AT(f32, self, 0x150) = lbl_1_rodata_13E28;
}

extern "C" bool fn_1_19AD8(void* self) {
    return AT(s32, self, 0x14C) == 2;
}

extern "C" void fn_1_19AEC(void* self) {
    AT(s32, self, 0x14C) = 3;
    AT(f32, self, 0x150) = lbl_1_rodata_13E28;
}

extern "C" bool fn_1_19B04(void* self) {
    return AT(s32, self, 0x14C) == 0;
}
