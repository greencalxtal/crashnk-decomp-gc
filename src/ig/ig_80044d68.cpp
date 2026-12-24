// ig unit .text 0x80044D68-0x80044E28
// Engine unit (1 function): finds the reference field of `obj` holding `value`
// and forwards it to fn_80038B0C. Equivalent C.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
extern void* lbl_80233940;
void* fn_80056674(void* meta, igS32 index);
igS32 fn_80056B18(void* meta);
igU8 fn_8005A5AC(void* obj, void* meta);
void fn_80038B0C(void* target, void* self, igS32 value, void* arg2);
}

extern "C" igS32 fn_80044D68(void* obj, void* target, void* value) {
    void* meta = ((void* (*)(void*))VFN(obj, 0x4C))(obj);
    for (igS32 i = 0; i < fn_80056B18(meta); i++) {
        void* field = fn_80056674(meta, i);
        if (fn_8005A5AC(field, lbl_80233940) && FLD(void*, obj, FLD(igU32, field, 8)) == value) {
            fn_80038B0C(target, obj, FLD(igS32, field, 0xC), value);
            return 1;
        }
    }
    return 0;
}
