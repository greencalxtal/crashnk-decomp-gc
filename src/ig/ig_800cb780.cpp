// ig unit .text 0x800CB780-0x800CBB2C
// Engine unit (1 function): component bit widths of an image format. Nothing is
// written for format 0x8000 (fn_800CBF94).
#include "ig/ig_types.h"

extern "C" bool fn_800CBF94(igS32 format);

extern "C" void fn_800CB780(igS32 format, igS32* a, igS32* b, igS32* c, igS32* d, igS32* e, igS32* f,
                            igS32* g) {
    if (fn_800CBF94(format)) {
        return;
    }
    *a = 0;
    *b = 0;
    *c = 0;
    *d = 0;
    *e = 0;
    *f = 0;
    *g = 0;
    switch (format) {
    case 0x0:
    case 0x17:
        *a = 8;
        break;
    case 0x1:
        *f = 8;
        break;
    case 0x2:
    case 0x19:
        *a = 4;
        *f = 4;
        break;
    case 0x3:
    case 0x18:
        *a = 8;
        *f = 8;
        break;
    case 0x4:
        *c = 3;
        *d = 3;
        *e = 2;
        *f = 0;
        break;
    case 0x11:
    case 0x1a:
        *g = 8;
        break;
    case 0x12:
    case 0x1b:
        *g = 16;
        break;
    case 0x13:
        *g = 24;
        break;
    case 0x14:
    case 0x1c:
        *g = 32;
        break;
    case 0x5:
        *c = 8;
        *d = 8;
        *e = 8;
        *f = 0;
        break;
    case 0x6:
        *c = 2;
        *d = 2;
        *e = 2;
        *f = 2;
        break;
    case 0x7:
        *c = 8;
        *d = 8;
        *e = 8;
        *f = 8;
        break;
    case 0x8:
        *c = 5;
        *d = 5;
        *e = 5;
        *f = 1;
        break;
    case 0xa:
    case 0x16:
        *c = 5;
        *d = 6;
        *e = 5;
        break;
    case 0x9:
        *c = 4;
        *d = 4;
        *e = 4;
        *f = 4;
        break;
    case 0xb:
        *c = 3;
        *d = 3;
        *e = 2;
        *f = 8;
        break;
    case 0x10000:
        *b = 8;
        break;
    case 0x10001:
        *b = 4;
        break;
    case 0x10002:
        *b = 8;
        *f = 8;
        break;
    case 0xc:
    case 0x15:
        *c = 4;
        *d = 4;
        *e = 4;
        *f = 4;
        break;
    case 0xd:
    case 0xe:
    case 0x22:
        *c = 1;
        *d = 1;
        *e = 1;
        *f = 1;
        break;
    case 0xf:
    case 0x10:
        *c = 2;
        *d = 2;
        *e = 2;
        *f = 2;
        break;
    case 0x1d:
        *c = 8;
        *d = 8;
        break;
    case 0x1e:
        *c = 16;
        *d = 16;
        break;
    case 0x1f:
        *c = 5;
        *d = 5;
        *f = 6;
        break;
    case 0x20:
        *c = 8;
        *d = 8;
        *e = 8;
        *f = 8;
        break;
    case 0x21:
        *c = 8;
        *d = 8;
        *e = 8;
        *f = 8;
        break;
    }
}
