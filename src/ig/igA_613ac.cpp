// Engine unit .text 0x800613AC..0x800614A8: reads `count` indexed element ids
// out of a brace/bracket text form (1 function).
#include "ig/ig_object.h"

extern "C" {
char* fn_80061150(char* s, char c);
void* fn_8002ACB4(void* owner, igS32 index);
extern char lbl_801FB558[];
int sscanf(const char*, const char*, ...);
}

extern "C" igS32 fn_800613AC(void* unused, char* str, igS32* out, igS32 count, void* owner) {
    char* start = str;
    char* p = str;
    for (igS32 i = 0; i < count; i++) {
        p = fn_80061150(p, '{');
        if (owner) {
            p = fn_80061150(p, '[');
            igS32 index;
            if (sscanf(p, lbl_801FB558, &index) == 0)
                index = -1;
            if (index >= 0 && index < *(igS32*)((char*)owner + 8)) {
                void* obj = fn_8002ACB4(owner, index);
                if (obj)
                    out[i] = *(igS32*)((char*)obj + 0x18);
                else
                    out[i] = 0;
            } else {
                out[i] = 0;
            }
        } else {
            out[i] = 0;
        }
    }
    return p - start;
}
