// Engine unit .text 0x80062AB0..0x80062CBC: matches one ini-style path
// pattern against a string and stores the parsed value (1 function).
#include "ig/ig_object.h"

extern "C" {
extern igU8 __ctype_map[];
extern char lbl_801FB690[];
extern igResult lbl_802339D8;
void fn_800541BC(igResult* result, igS32 ctx, char* token, igS32* value);
igU32 strlen(const char*);
char* strstr(char* s, char* find);
igS32 strncmp(const char* a, const char* b, igU32 n);
char* strncpy(char* dst, char* src, igU32 n);
igS32 sscanf(const char* s, const char* fmt, ...);
}

extern "C" igS32 fn_80062AB0(char* path, igS32* value, igS32 ctx, char* pattern) {
    char token[256];
    igS32 result;
    char* table = lbl_801FB690;
    char* p = path;
    char* q = pattern;
    char* found = path + strlen(table);
    while (*p && (__ctype_map[(igU8)*p] & 6))
        p++;
    while (*p && *q && *p == *q) {
        p++;
        q++;
    }
    if (*q == '%') {
        char c = q[1];
        q++;
        if (c == 's')
            q++;
    }
    if (*q) {
        found = strstr(p, q);
        if (!found)
            return 0;
    }
    if (__ctype_map[(igU8)*p] & 0x10) {
        if (strncmp(path, table + 0x5C, 2) == 0) {
            if (sscanf(path, table + 0x60, value) == 1)
                return 1;
            return 0;
        }
        if (sscanf(path, table + 0x68, value) == 1)
            return 1;
        return 0;
    }
    char* start = p;
    while (*p && !(__ctype_map[(igU8)*p] & 6) && p < found)
        p++;
    if (*start) {
        igS32 len = p - start;
        if (len > 0xFF)
            len = 0xFF;
        strncpy(token, start, len);
        token[len] = 0;
        igResult res;
        fn_800541BC(&res, ctx, token, value);
        result = res.value;
        if (result == lbl_802339D8.value)
            return 1;
        return 0;
    }
    return 0;
}
