// ig unit .text 0x8003965C-0x80039794: split the next comma-separated path element out of *self into buf.
#include "ig/ig_object.h"

extern "C" {
char* strchr(const char* s, int c);
unsigned long strlen(const char* s);
char* strcpy(char* dst, const char* src);
char* strncpy(char* dst, const char* src, unsigned long n);
int strcmp(const char* a, const char* b);
char* strcat(char* dst, const char* src);
extern char lbl_801F5C38[];
extern char lbl_801F5C50[];
}

extern "C" igS32 fn_8003965C(char** self, char* buf, igS32 size) {
    char* s = *self;
    buf[0] = 0;
    if (!s || *s == 0)
        return 0;
    char* comma = strchr(s, ',');
    unsigned long len;
    if (!comma) {
        len = strlen(s);
        if ((igU32)(size - 2) <= len)
            return 0;
        strcpy(buf, s);
        *self = 0;
    } else {
        len = (unsigned long)(comma - s);
        if ((igU32)(size - 2) <= len)
            return 0;
        strncpy(buf, s, len);
        buf[len] = 0;
        *self = comma + 1;
    }
    if (strcmp(buf, lbl_801F5C38) == 0) {
        buf[0] = 0;
        return 1;
    }
    char last = buf[len - 1];
    if (last == '/' || last == '\\')
        return 1;
    strcat(buf, lbl_801F5C50);
    return 1;
}
