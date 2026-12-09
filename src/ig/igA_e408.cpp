// Engine unit .text 0x8005E408..0x8005E4F8: formats a message into a 4 KB
// buffer and sends it to the engine log object, or writes it to the error
// stream (1 function).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern void* lbl_80233864;
extern igU8 lbl_801FAC98[];
extern char __files[];
igS32 vsnprintf(char* buf, igU32 size, const char* fmt, void* args);
igS32 fprintf(void* file, const char* fmt, ...);
void fn_800793F0(void* file, const char* fmt, void* args);
}

extern "C" void fn_8005E408(const char* fmt, void* args) {
    char buf[0x1000];
    igU8* base = lbl_801FAC98;
    if (lbl_80233864 && base[3]) {
        igS32 n = vsnprintf(buf, 0x1000, fmt, args);
        if (n < 0 || n >= 0x1000) {
            buf[0xFFF] = 0;
            n = 0x1000;
        }
        ((igObjectVt3*)lbl_80233864)->v0x068(buf, (void*)n, (void*)1);
        if (base[4])
            fprintf(__files + 0xA0, (const char*)(base + 8), buf);
    } else if (base[4]) {
        fn_800793F0(__files + 0xA0, fmt, args);
    }
}
