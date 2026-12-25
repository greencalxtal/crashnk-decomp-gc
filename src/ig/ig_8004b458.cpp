// ig unit .text 0x8004B458-0x8004C1A4
// Engine unit: hex dump of a memory range to a file or the console.
#include "ig/ig_object.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
extern char lbl_801F86F8[]; /* "w" and the formats */
igObject* fn_80039850(void* pool);
void fn_8005E220(const char* format, ...);
void fn_8005E4F8();
}

#define PRINTF ((void (*)(igObject*, const char*, ...))VFN(file, 0x70))
#define PRINT(off, ...)                               \
    do {                                              \
        if (file)                                     \
            PRINTF(file, base + (off), __VA_ARGS__);  \
        else {                                        \
            fn_8005E220(base + (off), __VA_ARGS__);   \
            fn_8005E4F8();                            \
        }                                             \
    } while (0)
#define NEWLINE()                          \
    do {                                   \
        if (file)                          \
            PRINTF(file, base + 0x24);     \
        else {                             \
            fn_8005E220(base + 0x24);      \
            fn_8005E4F8();                 \
        }                                  \
    } while (0)

/* Lines of `perLine` items of `step` bytes until `end` is passed. */
#define DUMP(step, fmt, value)                                        \
    {                                                                 \
        igU32 mask = (1 << (digits * 4)) - 1;                           \
        const igU8* p = start;                                        \
        while (more) {                                                \
            if (showAddr) {                                           \
                if (digits < 8)                                       \
                    PRINT(0x4, digits, (igU32)p & mask);                \
                else                                                  \
                    PRINT(0x10, p);                                   \
            }                                                         \
            for (igU32 i = 0; i < perLine; i++) {                       \
                PRINT(fmt, value);                                    \
                p += step;                                            \
                if (!((igU64)(igU32)p < end)) {                         \
                    more = 0;                                         \
                    break;                                            \
                }                                                     \
            }                                                         \
            NEWLINE();                                                \
        }                                                             \
    }

extern "C" void fn_8004B458(igU32 unit, igU32 perLine, igU32 digits, const igU8* start, igU64 length, const char* path) {
    char* base = lbl_801F86F8;
    igU8 showAddr = digits != 0;
    igU8 more = 1;
    igObject* file = 0;
    if (unit < 1)
        unit = 1;
    else if (unit > 8)
        unit = 8;
    if (path) {
        file = fn_80039850(0);
        /* Retail keeps the file object referenced when the open fails. */
        if (!((igU32 (*)(igObject*, const char*, const char*))VFN(file, 0x58))(file, path, base))
            return;
    }
    igU64 end = length + (igU32)start;
    switch (unit) {
    case 1: DUMP(1, 0x1C, *p); break;
    case 2: DUMP(2, 0x28, *(const igU16*)p); break;
    case 3: DUMP(3, 0x30, *(const igU32*)p & 0xFFFFFF); break;
    case 4: DUMP(4, 0x38, *(const igU32*)p); break;
    case 5: DUMP(5, 0x40, *(const igU64*)p & 0xFFFFFFFFFFULL); break;
    case 6: DUMP(6, 0x48, *(const igU64*)p & 0xFFFFFFFFFFFFULL); break;
    case 7: DUMP(7, 0x50, *(const igU64*)p & 0xFFFFFFFFFFFFFFULL); break;
    default: DUMP(8, 0x58, *(const igU64*)p); break;
    }
    if (file) {
        ((void (*)(igObject*))VFN(file, 0x5C))(file);
        file->release();
    }
}
