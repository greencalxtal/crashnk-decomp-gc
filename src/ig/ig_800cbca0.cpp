// ig unit .text 0x800CBCA0-0x800CBD90
// Engine unit (1 function): releases the object's block and re-binds it from
// the shared pool at lbl_802333A8 (created on first use).
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" {
void fn_80058A64();
igU32 fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, igU32 size);
void fn_8005A814(void* self, igU32 block);
void fn_8006BD54(void* block, void* header);
void fn_800CBD90(void* self);
extern igU32 lbl_802333A8;
}

extern "C" void fn_800CBCA0(void* self) {
    fn_80058A64();
    igU32 size = FLD(igU32, self, 0x38);
    if (size != 0) {
        if (lbl_802333A8 == 0) {
            igU32 p = fn_80046988(0x10);
            if (p != 0)
                p = (igU32)fn_8004679C((void*)p);
            lbl_802333A8 = p;
        }
        void* old = FLD(void*, self, 0x58);
        igU32 pooled = (igU32)fn_800468DC((void*)lbl_802333A8, size);
        if (old != 0) {
            igU8* hdr = (igU8*)old - 8;
            igS32 refs = FLD(igS32, hdr, 4) - 1;
            FLD(igS32, hdr, 4) = refs;
            if (refs == 0)
                fn_8006BD54(FLD(void*, hdr, 0), hdr);
        }
        FLD(igU32, self, 0x58) = pooled;
        fn_8005A814(self, FLD(igU32, self, 0x38));
        FLD(igU32, self, 0x38) = 0;
    }
    fn_800CBD90(self);
}
