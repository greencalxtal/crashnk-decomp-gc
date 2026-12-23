// REL unit .text 0x1D49CC..0x1D4A1C (from tu_1d49cc).
//
// fn_1_1D49CC(self, count, srcA, srcB, srcC, srcD): arr = self+0x4;
//   arr+0x68 = count; for i in 0..count-1 (reload arr+0x68 each time):
//   e = arr + i*4 (byte offset); e+0x28 = srcA[i]; e+0x08 = srcB[i];
//   e+0x48 = srcC[i]; e+0x6C = srcD[i] (all word loads/stores).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

struct Arr {
    char pad0[0x68];
    s32 f68;  // 0x68
};

struct Self {
    char pad0[4];
    Arr* f4;  // 0x4
};

extern "C" void fn_1_1D49CC(Self* self, s32 count, s32* srcA, s32* srcB,
                           s32* srcC, s32* srcD) {
    s32 i;
    Arr* arr = self->f4;

    arr->f68 = count;
    for (i = 0; i < arr->f68; i++) {
        char* e = (char*)arr + i * 4;
        *(s32*)(e + 0x28) = srcA[i];
        *(s32*)(e + 0x08) = srcB[i];
        *(s32*)(e + 0x48) = srcC[i];
        *(s32*)(e + 0x6C) = srcD[i];
    }
}
