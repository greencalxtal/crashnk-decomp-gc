// ig unit .text 0x8002C894-0x8002C92C

#include "ig/ig_driver_db.h"

extern "C" {
extern char lbl_801F3640[]; /* "%g" */
int sprintf(char* out, const char* fmt, ...);
}

/* Returns (through `out`) the interned text of a number; `self` is unused. */
extern "C" void fn_8002C894(char** out, void* self, const double* value) {
    char buf[0x400];
    sprintf(buf, lbl_801F3640, *value);
    *out = intern(buf);
}
