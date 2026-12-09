// Engine unit .text 0x80062850..0x80062AB0: parses one command-line token
// stream against a pattern, then either reads a numeric option through
// sscanf or dispatches "key=value" words through fn_800541BC (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FB690[];
extern igU8 __ctype_map[];
void fn_800541BC(igS32* result, void* ctx, const char* text, igS32* value);
int sscanf(const char* text, const char* fmt, ...);
char* strstr(const char* haystack, const char* needle);
igU32 strlen(const char* s);
int strncmp(const char* a, const char* b, igU32 n);
char* strncpy(char* dst, const char* src, igU32 n);
}

static inline igS32 isSpace(igS32 c) {
    return __ctype_map[(igU8)c] & 6;
}

static inline igS32 isDigit(igS32 c) {
    return __ctype_map[(igU8)c] & 0x10;
}

extern "C" igS32 fn_80062850(char* line, igS32* out, void* ctx, char* pattern) {
    char* base = lbl_801FB690;
    char* p = line;
    igU32 lineLen = strlen(line);
    *out = 0;
    char* end = line + lineLen;
    igS32 ok = 1;
    while (*p && isSpace(*p))
        p++;
    while (*p && *pattern && *p == *pattern) {
        p++;
        pattern++;
    }
    if (*pattern == '%') {
        pattern++;
        if (*pattern == 's')
            pattern++;
    }
    if (*pattern) {
        char* found = strstr(p, pattern);
        if (found)
            end = found;
        else
            ok = 0;
    }
    if (isDigit(*p)) {
        if (strncmp(line, base + 0x5C, 2) == 0) {
            if (sscanf(line, base + 0x60, out) == 1)
                return 1;
        } else if (sscanf(line, base + 0x68, out) == 1) {
            return 1;
        }
        goto done;
    }
    while (*p && p < end) {
        while (*p && isSpace(*p))
            p++;
        char* start = p;
        while (*p && !isSpace(*p) && p < end)
            p++;
        if (*start) {
            igS32 len = p - start;
            if (len > 0xFF)
                len = 0xFF;
            char buf[0x100];
            strncpy(buf, start, len);
            buf[len] = 0;
            igS32 value = 0;
            igS32 res;
            fn_800541BC(&res, ctx, buf, &value);
            if (res == (igS32)lbl_802339D8.value)
                *out |= value;
            else
                ok = 0;
        }
    }
done:
    return ok;
}
