// igGamecubeFile::scanf, .text 0x8003B470-0x8003B760.
#include "ig/ig_gamecube_file.h"
#include "sdk/msl/stdarg.h"

extern "C" {
unsigned long strlen(const char* s);
char* strcat(char* dst, const char* src);
int sscanf(const char* str, const char* fmt, ...);
extern unsigned char __ctype_map[256];
extern const char lbl_801F62A0[];  // "%n"
}

static inline int isSpace(int c) {
    return __ctype_map[(igU8)c] & 6;
}

// Runs one conversion of the format at a time through sscanf on the loaded
// file; the appended %n gives the characters to skip.
extern "C" igS32 fn_8003B470(igGamecubeFile* self, const char* format, ...) {
    enum { kScan, kLiteral, kConversion };
    va_list args;
    char part[0x200];

    if (self->_streaming)
        return -1;
    va_start(args, format);
    if (!format)
        return 0;

    igS32 length = strlen(format);
    igS32 i = 0;
    igS32 total = 0;
    while (i < length) {
        igS32 state = kScan;
        igS32 n = 0;
        while (state == kScan) {
            if (i == length) {
                state = kLiteral;
            } else if (format[i] != '%') {
                part[n++] = format[i++];
            } else if (format[i] == '%' && format[i + 1] == '%') {
                part[n++] = format[i++];
                part[n++] = format[i++];
            } else if (format[i] == '%') {
                part[n++] = format[i++];
                while (!(isSpace(format[i]) || format[i] == 'u' || format[i] == 'x' || format[i] == 'i' ||
                         format[i] == 's' || format[i] == 'S' || format[i] == 'c' || format[i] == 'd' ||
                         format[i] == 'e' || format[i] == 'f' || format[i] == 'g' || format[i] == 'C' ||
                         format[i] == ']' || format[i] == 'n' || format[i] == 'o' || format[i] == 'p' ||
                         i == length))
                    part[n++] = format[i++];
                if (!isSpace(format[i]))
                    part[n++] = format[i++];
                state = kConversion;
            }
        }
        part[n] = 0;
        strcat(part, lbl_801F62A0);
        if (state == kLiteral) {
            igS32 used = 0;
            sscanf((char*)self->_buffer + self->_position, part, &used);
            self->_position += used;
        } else {
            void* out = va_arg(args, void*);
            igS32 used = 0;
            igS32 result = sscanf((char*)self->_buffer + self->_position, part, out, &used);
            if (result == -1)
                break;
            total += result;
            self->_position += used;
        }
    }
    va_end(args);
    return total;
}
