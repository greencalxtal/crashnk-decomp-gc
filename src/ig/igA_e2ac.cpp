// Engine unit .text 0x8005E2AC..0x8005E37C: formats a message into a 4 KB
// buffer and sends it to the engine log object, or echoes it to the console
// (1 function).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern void* lbl_80233860;
extern igU8 lbl_801FAC98[];
igS32 vsnprintf(char* buf, igU32 size, const char* fmt, void* args);
void fn_800795F4(igU8* fmt, ...);
igS32 vprintf(const char* fmt, void* args);
}

extern "C" void fn_8005E2AC(const char* fmt, void* args) {
    char buf[0x1000];
    igU8* base = lbl_801FAC98;
    if (lbl_80233860 && base[0]) {
        igS32 n = vsnprintf(buf, 0x1000, fmt, args);
        if (n < 0 || n >= 0x1000) {
            buf[0xFFF] = 0;
            n = 0x1000;
        }
        ((igObjectVt3*)lbl_80233860)->v0x068(buf, (void*)n, (void*)1);
        if (base[1])
            fn_800795F4(base + 8, buf);
    } else if (base[1]) {
        vprintf(fmt, args);
    }
}
