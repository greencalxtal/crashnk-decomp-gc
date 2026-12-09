// Engine unit .text 0x80062CBC..0x80062D70: looks a record up and applies it.
#include "ig/ig_types.h"

extern "C" void* fn_800633C4(void*, void*, void*, void*);
extern "C" void fn_80062AB0(void*, void*, void*, char*);
extern "C" void fn_80062E44(void*, void*, void*, void*);
extern "C" void* lbl_801FC674;
extern "C" char lbl_801FB6FC[];

extern "C" bool fn_80062CBC(void* a, void* b, void* c, void* d, void** out,
                             void* value, igU8 flag) {
    void* record = fn_800633C4(a, b, c, 0);
    if (record) {
        void* field = *(void**)((char*)record + 0xC);
        void* name = *(void**)((char*)field + 8);
        if (!name)
            name = lbl_801FC674;
        fn_80062AB0(name, out, d, lbl_801FB6FC);
    } else {
        *out = value;
        if (flag)
            fn_80062E44(a, b, c, value);
    }
    return record != 0;
}
