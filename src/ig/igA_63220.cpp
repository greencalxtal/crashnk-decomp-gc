// Engine unit .text 0x80063220..0x800633C4: reads one logical line of an ini
// stream, honouring '#', ';' and '//' comments and backslash continuations.
#include "ig/ig_types.h"
#include "ig/ig_vtable.h"

extern "C" igU8 fn_80063220(void* self, igObjectVt0* file, char* line, igS32* lineNo) {
    igS32 c = (igS32)file->v0x078();
    igS32 prev = 0;
    igU8 comment = 0;
    igS32 len = 0;
    igU8 got = 0;
    igU8 skipWs = 1;

    while (c != -1 && c != 0) {
        while (skipWs) {
            if (c == ' ' || c == '\t') {
                prev = c;
                c = (igS32)file->v0x078();
            } else {
                skipWs = 0;
            }
        }
        if (c == '\r') {
            c = (igS32)file->v0x078();
            continue;
        }
        if (c != '\n') {
            if (!comment) {
                if (c == ';') {
                    comment = 1;
                } else if (c == '/' && prev == '/') {
                    comment = 1;
                    len--;
                } else {
                    if (len < 4095)
                        line[len] = c;
                    len++;
                }
            }
        } else {
            if (prev == '\\') {
                (*lineNo)++;
                skipWs = 1;
                if (!comment)
                    len--;
            } else {
                break;
            }
        }
        prev = c;
        c = (igS32)file->v0x078();
    }
    if (len > 0 || c != -1) {
        (*lineNo)++;
        got = 1;
    }
    if (len >= 4096)
        len = 4095;
    line[len] = 0;
    return got;
}
