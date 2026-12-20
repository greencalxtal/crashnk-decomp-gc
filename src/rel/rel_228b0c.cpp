// REL unit .text 0x228B0C..0x228CF4: vvSmartParticleArray instantiate
// (allocate, construct, read the class-size word, destroy).
#include "rel/vv_particle.h"

extern "C" {
void fn_80007024(void* arr, void* a, void* b, int c, int d, int e);
void fn_80006FAC(void* arr, void* b, int c, int d);
void fn_1_1E61E4();
void fn_1_128F8();
extern char lbl_1_data_32E4C[];
}

struct SmartParticleArray : ParticleBase {
    u8 pad48[0x1C];
    u8 arr[8];  // 0x64
    SmartParticleArray() {
        vt = (void**)lbl_1_data_32E4C;
        fn_80007024(arr, (void*)fn_1_1E61E4, (void*)fn_1_128F8, 4, 2, 0);
    }
    ~SmartParticleArray() {
        vt = (void**)lbl_1_data_32E4C;
        fn_80006FAC(arr, (void*)fn_1_128F8, 4, 2);
    }
};

extern "C" s32 fn_1_228B0C() {
    SmartParticleArray* p = new SmartParticleArray;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
