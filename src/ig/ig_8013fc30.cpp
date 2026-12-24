// Vector/string conversion: parse 3 or 4 values from a string, format them into a pooled string.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
int sscanf(const char* str, const char* fmt, ...);
igS32 fn_800A2AA4(const char* str, void* out, igS32 count, igS32 size, igS32 type);
void* fn_8006AF4C(void* pool);
igU32 fn_8006A9FC(void* self, const char* fmt, ...);
void* fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
extern char* lbl_801FC674;
extern void* lbl_802333A8; // string pool, created on first use
}

extern "C" igS32 fn_8013FC30(const char* str, igF32* out, const char* fmt) {
    if (fmt)
        return sscanf(str, fmt, &out[0], &out[1], &out[2]) == 3;
    return fn_800A2AA4(str, out, 3, 4, 1) != 0;
}

extern "C" igS32 fn_8013FC98(const char* str, igF32* out, const char* fmt) {
    if (fmt)
        return sscanf(str, fmt, &out[0], &out[1], &out[2], &out[3]) == 4;
    return fn_800A2AA4(str, out, 4, 4, 1) != 0;
}

static inline char* intern(const char* text) {
    if (!lbl_802333A8) {
        void* pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    return fn_800468DC(lbl_802333A8, text);
}

static inline char* internBuffer(void* buffer) {
    char* s = *(char**)((char*)buffer + 8);
    if (!s)
        s = lbl_801FC674;
    if (!s)
        return 0;
    return intern(s);
}

extern "C" void fn_8013FD04(char** out, const igF32* v, const char* fmt) {
    void* buffer = fn_8006AF4C(0);
    fn_8006A9FC(buffer, fmt, v[0], v[1], v[2]);
    *out = internBuffer(buffer);
    if (buffer)
        ((igObject*)buffer)->release();
}

extern "C" void fn_8013FDFC(char** out, const igF32* v, const char* fmt) {
    void* buffer = fn_8006AF4C(0);
    fn_8006A9FC(buffer, fmt, v[0], v[1], v[2], v[3]);
    *out = internBuffer(buffer);
    if (buffer)
        ((igObject*)buffer)->release();
}
