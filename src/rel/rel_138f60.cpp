// REL unit .text 0x138F60..0x139724 (carved from auto/tu_138cf0).
//
// fn_1_138F60 is the REL formatter core behind fn_1_13A2DC (the variadic
// front end): a printf-style parser that writes through fn_1_13A2BC (bounded
// putc into dst with a running count) and hands each conversion to
// fn_1_139844 (integers), fn_1_139E64 (floating point) or fn_1_139724
// (strings). It returns the count of characters the format would produce,
// like vsnprintf, and always terminates dst when size is non-zero.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_138cf0.s); every call's arguments were
// traced in the asm. The parser is the retail state machine: state 0 copies
// text / sees '%', 1 flags, 2 field width, 3 '.', 4 precision, 5 length
// modifier, 6 conversion, 7 end. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "sdk/msl/stdarg.h"

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
extern char lbl_1_data_18D98[];

// Bounded putc: dst[*count] = c when *count < size, *count always advances.
void fn_1_13A2BC(char* dst, s32* count, s32 size, s32 c);
// Integer conversion: value in the requested base with width/precision/flags.
void fn_1_139844(char* dst, s32* count, s32 size, s32 value, s32 base,
                 s32 width, s32 precision, s32 flags);
// Floating-point conversion (value in f1).
void fn_1_139E64(char* dst, s32* count, s32 size, s32 width, s32 precision,
                 s32 flags, double value);
// String conversion.
void fn_1_139724(char* dst, s32* count, s32 size, char* str, s32 flags,
                 s32 width, s32 precision);

s32 fn_1_138F60(char* dst, s32 size, const char* fmt, va_list ap) {
    va_list args;
    const char* p;
    s8 c;
    s32 count;
    s32 state;
    s32 flags;
    s32 length;
    s32 width;
    s32 precision;
    s32 value;

    args[0] = ap[0];

    count = 0;
    state = 0;
    flags = 0;
    length = 0;
    width = 0;
    precision = -1;
    p = fmt;
    c = *p++;

    for (;;) {
        if (state == 7)
            break;
        if (c == 0)
            state = 7;

        if (state == 0) {
            if (c == '%') {
                state = 1;
            } else {
                fn_1_13A2BC(dst, &count, size, c);
            }
            c = *p++;
            continue;
        }

        if (state == 1) {
            if (c == '-')
                flags |= 0x1;
            else if (c == '+')
                flags |= 0x2;
            else if (c == ' ')
                flags |= 0x4;
            else if (c == '#')
                flags |= 0x8;
            else if (c == '0')
                flags |= 0x10;
            else
                state = 2;
            if (state == 1)
                c = *p++;
            continue;
        }

        if (state == 2) {
            if (c >= '0' && c <= '9') {
                width = width * 10 + (c - '0');
                c = *p++;
                continue;
            }
            if (c == '*') {
                width = va_arg(args, int);
                c = *p++;
                state = 3;
                continue;
            }
            state = 3;
            continue;
        }

        if (state == 3) {
            if (c == '.') {
                state = 4;
                c = *p++;
                continue;
            }
            state = 5;
            continue;
        }

        if (state == 4) {
            if (c >= '0' && c <= '9') {
                if (precision < 0)
                    precision = 0;
                precision = precision * 10 + (c - '0');
                c = *p++;
                continue;
            }
            if (c == '*') {
                precision = va_arg(args, int);
                c = *p++;
                state = 5;
                continue;
            }
            state = 5;
            continue;
        }

        if (state == 5) {
            if (c == 'h') {
                length = 1;
                c = *p++;
                state = 6;
                continue;
            }
            if (c == 'l') {
                length = 2;
                c = *p++;
                if (c == 'l') {
                    length = 4;
                    c = *p++;
                }
                state = 6;
                continue;
            }
            if (c == 'L') {
                length = 3;
                c = *p++;
                state = 6;
                continue;
            }
            state = 6;
            continue;
        }

        if (state == 6) {
            if (c == 'd' || c == 'i') {
                value = va_arg(args, int);
                fn_1_139844(dst, &count, size, value, 10, width, precision,
                            flags);
            } else if (c == 'o') {
                value = va_arg(args, int);
                fn_1_139844(dst, &count, size, value, 8, width, precision,
                            flags | 0x40);
            } else if (c == 'u') {
                value = va_arg(args, int);
                fn_1_139844(dst, &count, size, value, 10, width, precision,
                            flags | 0x40);
            } else if (c == 'x' || c == 'X') {
                if (c == 'X')
                    flags |= 0x20;
                value = va_arg(args, int);
                fn_1_139844(dst, &count, size, value, 16, width, precision,
                            flags | 0x40);
            } else if (c == 'p') {
                value = va_arg(args, int);
                fn_1_139844(dst, &count, size, value, 16, width, precision,
                            flags);
            } else if (c == 'f') {
                double d = va_arg(args, double);
                fn_1_139E64(dst, &count, size, width, precision, flags, d);
            } else if (c == 'e' || c == 'E' || c == 'g' || c == 'G') {
                // Retail consumes the argument but prints nothing for these.
                (void)va_arg(args, double);
            } else if (c == 'c') {
                value = va_arg(args, int);
                fn_1_13A2BC(dst, &count, size, (s8)value);
            } else if (c == 's') {
                char* s = va_arg(args, char*);
                if (s == 0)
                    s = lbl_1_data_18D98;
                if (precision == -1)
                    {
                        s32 n = 0;
                        while (s[n])
                            n++;
                        precision = n;
                    }
                if (width > 0 && precision >= 0 && width > precision)
                    precision = width;
                fn_1_139724(dst, &count, size, s, flags, width, precision);
            } else if (c == 'n') {
                char* out = va_arg(args, char*);
                if (length == 1)
                    *(s16*)out = (s16)count;
                else
                    *(s32*)out = count;
            } else if (c == '%') {
                fn_1_13A2BC(dst, &count, size, '%');
            } else if (c == 'w') {
                p++;  // retail skips one more character after "%w"
            }

            c = *p++;
            state = 0;
            flags = 0;
            width = 0;
            length = 0;
            precision = -1;
            continue;
        }
    }

    if (size != 0) {
        if (count < size - 1)
            dst[count] = 0;
        else if (size > 0)
            dst[size - 1] = 0;
    }
    return count;
}
} // extern "C"
