// Engine unit .text 0x800627B4..0x80062850: signed-byte meta-field getter
// (1 function), the s8 sibling of fn_80062054.
#include "ig/ig_object.h"

extern "C" {
void* fn_800633C4(void* a, void* b, void* c, void* flags);
igU8 fn_8006A894(void* handle, void* out);
void fn_80062F44(void* a, void* b, void* c, igS8 value);
}

extern "C" igU8 fn_800627B4(void* a, void* b, void* c, igS8* out, igS8 def, igU8 flag) {
    igU8 ret = 0;
    void* h = fn_800633C4(a, b, c, 0);
    if (h && fn_8006A894(*(void**)((char*)h + 0xC), out))
        ret = 1;
    if (!ret) {
        *out = def;
        if (flag)
            fn_80062F44(a, b, c, def);
    }
    return ret;
}
