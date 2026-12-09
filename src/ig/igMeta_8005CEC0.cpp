// Engine unit .text 0x8005CEC0..0x8005CF60: compares two arrays element-wise.
#include "ig/ig_types.h"

extern "C" igU8 fn_8005A0CC(void*, void*);

extern "C" igS32 fn_8005CEC0(void* self, char* a, char* b) {
    for (igS32 i = 0; i < *(igS32*)((char*)self + 0x40); i++) {
        void* pa = *(void**)(a + *(igS32*)((char*)self + 8) + i * 4);
        void* pb = *(void**)(b + *(igS32*)((char*)self + 8) + i * 4);
        if (pa != pb) {
            if (!pa || !pb)
                return 0;
            if (!fn_8005A0CC(pa, pb))
                return 0;
        }
    }
    return 1;
}
