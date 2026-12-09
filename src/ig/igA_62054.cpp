// Engine unit .text 0x80062054..0x80062194: meta-field getters (2 functions).
// Each fetches the field handle from the class context and reads the value
// into the caller's slot, falling back to the default and reporting it.
#include "ig/ig_object.h"

extern "C" {
void* fn_800633C4(void* a, void* b, void* c, void* flags);
igU8 fn_8006A7E4(void* handle, void* out);
igU8 fn_8006A83C(void* handle, void* out);
void fn_80062E44(void* a, void* b, void* c, igS32 value);
void fn_80062E9C(void* a, void* b, void* c, float value);
}

extern "C" igU8 fn_80062054(void* a, void* b, void* c, igS32* out, igS32 def, igU8 flag) {
    igU8 ret = 0;
    void* h = fn_800633C4(a, b, c, 0);
    if (h && fn_8006A7E4(*(void**)((char*)h + 0xC), out))
        ret = 1;
    if (!ret) {
        *out = def;
        if (flag)
            fn_80062E44(a, b, c, def);
    }
    return ret;
}

extern "C" igU8 fn_800620F0(void* a, void* b, void* c, float* out, igU8 flag, float def) {
    igU8 ret = 0;
    void* h = fn_800633C4(a, b, c, 0);
    if (h && fn_8006A83C(*(void**)((char*)h + 0xC), out))
        ret = 1;
    if (!ret) {
        *out = def;
        if (flag)
            fn_80062E9C(a, b, c, def);
    }
    return ret;
}
