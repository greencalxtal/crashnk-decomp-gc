// Engine unit .text 0x80062E44..0x80062F98: meta-field value setters
// (4 functions). Each fetches the field handle from the class context and
// writes the parsed value into it.
#include "ig/ig_object.h"

extern "C" {
void* fn_800633C4(void* a, void* b, void* c, igS32 flags);
void fn_8006A950(void* handle, igS32 value, void* name);
void fn_8006A980(void* handle, void* name, float value);
void fn_8006A5D0(void* handle, void* value);
void fn_8006A9A4(void* handle, igS8 value, igS32 a);
extern char lbl_801FB6F8[];
extern char lbl_801FB700[];
}

extern "C" igS32 fn_80062E44(void* a, void* b, void* c, igS32 value) {
    void* h = fn_800633C4(a, b, c, 1);
    if (!h)
        return 0;
    fn_8006A950(*(void**)((char*)h + 0xC), value, lbl_801FB6F8);
    return 1;
}

extern "C" igS32 fn_80062E9C(void* a, void* b, void* c, float value) {
    void* h = fn_800633C4(a, b, c, 1);
    if (!h)
        return 0;
    fn_8006A980(*(void**)((char*)h + 0xC), lbl_801FB700, value);
    return 1;
}

extern "C" igS32 fn_80062EF4(void* a, void* b, void* c, void* value) {
    void* h = fn_800633C4(a, b, c, 1);
    if (!h)
        return 0;
    fn_8006A5D0(*(void**)((char*)h + 0xC), value);
    return 1;
}

extern "C" igS32 fn_80062F44(void* a, void* b, void* c, igS8 value) {
    void* h = fn_800633C4(a, b, c, 1);
    if (!h)
        return 0;
    fn_8006A9A4(*(void**)((char*)h + 0xC), value, 0);
    return 1;
}
