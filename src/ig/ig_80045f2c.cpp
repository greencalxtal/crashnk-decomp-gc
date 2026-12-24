// ig unit .text 0x80045F2C-0x80045F98
// Engine unit (1 function): frees the block at +8 through the object's pool
// unless the class at lbl_80233398 has flag 4. Equivalent C.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
extern void* lbl_80233398;
void* fn_8005A8B4(void* self);
}

extern "C" void fn_80045F2C(void* self) {
    void* meta = lbl_80233398;
    if (!meta || !(FLD(igU32, meta, 0x24) & 4)) {
        void* pool = fn_8005A8B4(self);
        ((void (*)(void*, void*))VFN(pool, 0xE4))(pool, FLD(void*, self, 8));
        FLD(void*, self, 8) = 0;
    }
}
