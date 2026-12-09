// Engine unit .text 0x8005E2AC..0x8005E37C: formatted log line to the engine
// sink (with a file mirror) or straight to stdout (1 function).
#include "ig/ig_object.h"
#include "sdk/msl/stdarg.h"

extern "C" {
extern void* lbl_80233860;
extern char lbl_801FAC98[];
int vsnprintf(char* buf, igU32 size, const char* fmt, va_list args);
int vprintf(const char* fmt, va_list args);
void fn_800795F4(void* stream, const char* text);
}

class igVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void vf24(char* buf, igS32 len, igS32 flag); // +0x68
};

extern "C" void fn_8005E2AC(const char* fmt, ...) {
    char buf[4096];
    va_list args;
    va_start(args, fmt);
    if (lbl_80233860 && lbl_801FAC98[0]) {
        igS32 n = vsnprintf(buf, 4096, fmt, args);
        if (n < 0 || n >= 4096) {
            buf[4095] = 0;
            n = 4096;
        }
        ((igVt*)lbl_80233860)->vf24(buf, n, 1);
        if (lbl_801FAC98[1])
            fn_800795F4(lbl_801FAC98 + 8, buf);
    } else if (lbl_801FAC98[1]) {
        vprintf(fmt, args);
    }
    va_end(args);
}
