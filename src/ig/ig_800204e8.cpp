// ig unit .text 0x800204E8-0x80020BC8
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_object.h"

extern "C" {
int sprintf(char*, const char*, ...);
char* strcat(char* dst, const char* src);
char* strcpy(char*, const char*);
unsigned long strlen(const char*);
char* strncat(char* dst, const char* src, unsigned long n);
char* strncpy(char* dst, const char* src, unsigned long n);
char* strrchr(const char* str, int chr);
extern char lbl_801F1160[];
extern char lbl_801F1164[];
extern char* lbl_80232A20;
}

#define VF(obj, off) ((*(void***)(obj))[(off) / 4])

typedef igResult (*LookupFn)(void*, igU32, char*, igS32, igS32*, char*, igS32, igS32*);
typedef igResult (*FormatFn)(void*, igU32, char*, igS32, char*, igS32, igS32, igS32, igS32);
typedef igS32 (*ReadyFn)(void*);
typedef igResult (*ResolveFn)(void*, igU32, char*, igS32, igS32*, igS32*, char*, igS32, igS32*);

#pragma auto_inline off

// Looks the address up, formats it, and returns the lookup result.
extern "C" void fn_800204E8(igResult* out, void* self, igU32 address, igS32 format,
                            igS32 dst, igS32 size) {
    char file[0x100];
    char name[0x100];
    igS32 offset;
    igS32 line;
    igResult found = ((LookupFn)VF(self, 0x60))(self, address, name, 0xFF, &offset, file, 0xFF, &line);
    ((FormatFn)VF(self, 0x64))(self, address, name, offset, file, line, format, dst, size);
    *out = found;
}

// Resolves an address through the context's symbol service, if it is ready.
extern "C" void fn_8002059C(igResult* out, void* self, igU32 address, char* name,
                            igS32 nameSize, igS32* offset, char* file, igS32 fileSize,
                            igS32* line) {
    void* service = lbl_802329D0->_50;
    if (service && ((ReadyFn)VF(service, 0x50))(service)) {
        igS32 symbol = 0;
        igS32 size = 0;
        igResult r = ((ResolveFn)VF(service, 0x60))(service, address, name, nameSize, &symbol,
                                                    &size, file, fileSize, line);
        if (r.value == lbl_802339D8.value) {
            *offset = address - symbol;
            *out = lbl_802339D8;
            return;
        }
    }
    if (name) {
        char buf[0x20];
        sprintf(buf, lbl_801F1164, address);
        strncpy(name, buf, nameSize);
    }
    *offset = 0;
    if (file)
        *file = 0;
    *line = 0;
    *out = lbl_802339DC;
}

// Builds a location string from a format whose letters select the parts;
// each letter may be followed by a quoted printf format.
extern "C" void fn_800206E0(igResult* out, void* self, igU32 address, const char* name,
                            igS32 offset, const char* file, igS32 line,
                            const signed char* format, char* dst, igS32 size) {
    igResult result = lbl_802339D8;
    char* base = lbl_801F1160;
    char spec[0x100];
    char custom[0x100];
    if (!format || !*format)
        format = (const signed char*)lbl_80232A20;
    if (!format || !*format)
        format = (const signed char*)(base + 0xC);
    if (size != 0)
        dst[0] = 0;
    while (*format) {
        int c = *format++;
        custom[0] = 0;
        if (c != '"' && *format == '\'') {
            igS32 n = 0;
            format++;
            while (*format && *format != '\'' && n < 0xFF) {
                if (*format == '\\') {
                    int e = *++format;
                    if (e == 'n')
                        custom[n++] = '\n';
                    else if (e == 'r')
                        custom[n++] = '\r';
                    else if (e == 't')
                        custom[n++] = '\t';
                } else {
                    custom[n++] = *format;
                }
                format++;
            }
            custom[n] = 0;
            if (*format == '\'')
                format++;
        }
        spec[0] = 0;
        switch (c) {
        case 'a':
            sprintf(spec, custom[0] ? custom : base + 4, address);
            break;
        case 'f': {
            const char* back = strrchr(file, '\\');
            const char* slash = strrchr(file, '/');
            const char* p;
            if (back && slash)
                p = back > slash ? back : slash;
            else if (back)
                p = back;
            else
                p = slash;
            p = p ? p + 1 : file;
            if (p && *p)
                sprintf(spec, custom[0] ? custom : base + 0x18, p);
            break;
        }
        case 'l':
            sprintf(spec, custom[0] ? custom : base + 0x1C, line);
            break;
        case 'o':
            sprintf(spec, custom[0] ? custom : base + 0x1C, offset);
            break;
        case 'p':
            if (file && *file)
                sprintf(spec, custom[0] ? custom : base + 0x18, file);
            break;
        case 's':
            sprintf(spec, custom[0] ? custom : base + 0x18, name);
            break;
        case '\\': {
            int e = *format++;
            if (e == 'n')
                strcpy(spec, base + 0x20);
            else if (e == 'r')
                strcpy(spec, base + 0x24);
            else if (e == 't')
                strcpy(spec, base + 0x28);
            break;
        }
        case '"': {
            signed char ch;
            while ((ch = *format) != 0 && ch != '"') {
                if (ch == '\\') {
                    int e = *++format;
                    if (e == 'n')
                        strcat(spec, base + 0x20);
                    else if (e == 'r')
                        strcat(spec, base + 0x24);
                    else if (e == 't')
                        strcat(spec, base + 0x28);
                } else {
                    sprintf(spec + strlen(spec), base + 0x2C, ch);
                }
                format++;
            }
            if (ch == '"')
                format++;
            break;
        }
        default:
            sprintf(spec, base + 0x2C, c);
            break;
        }
        strncat(dst, spec, size);
    }
    if (size > 1)
        dst[size - 1] = 0;
    *out = result;
}
