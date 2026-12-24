// ig unit .text 0x80039574-0x80039634: look up a config entry and feed it to fn_80039420.
#include "ig/ig_object.h"

extern "C" {
void* fn_8006AF4C(void* pool);
igU32 fn_80062194(void* cfg, igS32 n, char* name, void* out, char* def, igS32 a);
void fn_80039420(void* p);
extern char lbl_801F5C40[];
extern char* lbl_801F5C3C;
extern void* lbl_801FC674;
}

extern "C" void fn_80039574(void) {
    void* cfg = *(void**)((char*)lbl_802329D0 + 0x38);
    if (cfg) {
        void* tmp = fn_8006AF4C(0);
        fn_80062194(cfg, 2, lbl_801F5C40, &tmp, lbl_801F5C3C, 0);
        void* item = *(void**)((char*)tmp + 0x8);
        if (!item)
            item = lbl_801FC674;
        fn_80039420(item);
        if (tmp) {
            igS32 c = *(igS32*)((char*)tmp + 0x4) - 1;
            *(igS32*)((char*)tmp + 0x4) = c;
            if (!(c & 0x7FFFFF))
                fn_800590E4((igObject*)tmp);
        }
    }
}
