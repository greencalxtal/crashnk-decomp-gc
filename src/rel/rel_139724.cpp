// REL unit .text 0x139724..0x13A2DC (auto/tu_139724).
//
// The formatter helpers behind fn_1_138F60 (the printf-style parser):
//   fn_1_139724  string conversion (%s)
//   fn_1_139844  integer conversion (d i o u x X)
//   fn_1_139A64  decimal normalisation: splits a double into its integer part
//                (written through the pointer argument) and returns the
//                fraction, recursively refining three digit levels
//   fn_1_139E64  floating-point conversion (e E f F g G)
//   fn_1_13A2BC  bounded putc: dst[*count] = c when *count < size, and
//                *count always advances
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_139724.s); every call's arguments were
// traced in the asm. Equivalent C: the shapes do not reproduce retail's
// register allocation and constant pooling byte for byte. The algorithm is
// the retail one, including its quirks: both 'x' and 'X' print upper case in
// this implementation (flags bit 0x20 selects lbl_1_data_18F5C), %e/%g never
// print an exponent, and at most 0x137 digits are generated.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
extern char lbl_1_data_18F54[];   // "<NULL>"
extern char lbl_1_data_18F5C[];   // "0123456789ABCDEF"
extern char lbl_1_data_18F70[];   // "0123456789abcdef"
extern double lbl_1_rodata_162E0[7]; // 0, 1, 10, 0.5, 2^52+2^31, 0.1, 0.05

// Bounded putc.
void fn_1_13A2BC(char* dst, s32* count, s32 size, s32 c) {
    if (*count < size) {
        dst[*count] = (char)c;
    }
    *count += 1;
}

// Decimal normalisation. Writes the integer part to *ipart and returns the
// fraction. Each of the three levels scales x by 0.1 until trunc(x) is within
// 1.0 of x, then splits off trunc(x) * 10^n and recurses on the remainder.
double fn_1_139A64(double* ipart, double x) {
    double scale;
    double y;
    double d;
    double r;
    double s;
    double d2;
    double t;
    double d3;
    double f0;
    double f1;
    double tmp;
    int n;
    int last;
    int m;
    int last2;
    int k;
    int last3;
    int i;

    scale = 1.0;
    y = x;
    n = 0;
    last = 0;
    for (i = 0; i < 100; i++) {
        last = (int)y;
        d = (double)last;
        if (d <= y + 1.0 && d >= y - 1.0) {
            break;
        }
        y *= 0.1;
        n += 1;
        scale *= 10.0;
    }
    if (n == 100) {
        *ipart = 0.0;
        return 0.0;
    }
    if (n != 0) {
        double base = d * scale;
        r = x - base;
        s = 1.0;
        m = 0;
        last2 = 0;
        d2 = 0.0;
        for (i = 0; i < 100; i++) {
            last2 = (int)r;
            d2 = (double)last2;
            if (d2 <= r + 1.0 && d2 >= r - 1.0) {
                break;
            }
            r *= 0.1;
            m += 1;
            s *= 10.0;
        }
        if (m == 100) {
            *ipart = base;
            return 0.0;
        }
        if (m != 0) {
            double base2 = d2 * s;
            r -= base2;
            t = 1.0;
            k = 0;
            last3 = 0;
            d3 = 0.0;
            for (i = 0; i < 100; i++) {
                last3 = (int)r;
                d3 = (double)last3;
                if (d3 <= r + 1.0 && d3 >= r - 1.0) {
                    break;
                }
                r *= 0.1;
                k += 1;
                t *= 10.0;
            }
            if (k == 100) {
                f0 = 0.0;
                f1 = 0.0;
            } else if (k != 0) {
                double base3 = d3 * t;
                f1 = fn_1_139A64(&tmp, r - base3);
                f0 = tmp + base3;
            } else {
                f0 = d3;
                f1 = r - f0;
            }
            f0 += base2;
            *ipart = f0 + base;
            return f1;
        }
        f0 = d2;
        f1 = r - f0;
        *ipart = f0 + base;
        return f1;
    }
    *ipart = d;
    return y - *ipart;
}

// String conversion. width is the minimum field, precision the maximum number
// of characters emitted; flags bit 0 left-justifies.
void fn_1_139724(char* dst, s32* count, s32 size, char* str, s32 flags,
                 s32 width, s32 precision) {
    char* p;
    s32 len;
    s32 pad;
    s32 n;

    if (str == 0) {
        str = lbl_1_data_18F54;
    }
    p = str;
    len = 0;
    while (*p != 0) {
        len += 1;
        p += 1;
    }
    pad = width - len;
    if (pad < 0) {
        pad = 0;
    }
    if (flags & 1) {
        pad = -pad;
    }
    n = 0;
    while (pad > 0 && n < precision) {
        fn_1_13A2BC(dst, count, size, ' ');
        pad -= 1;
        n += 1;
    }
    while (*str != 0 && n < precision) {
        fn_1_13A2BC(dst, count, size, *str);
        str += 1;
        n += 1;
    }
    while (pad < 0 && n < precision) {
        fn_1_13A2BC(dst, count, size, ' ');
        pad += 1;
        n += 1;
    }
}

// Integer conversion. flags: 0x1 left, 0x2 plus, 0x4 space, 0x10 zero pad,
// 0x20 upper case, 0x40 unsigned (no sign).
void fn_1_139844(char* dst, s32* count, s32 size, s32 value, s32 base,
                 s32 width, s32 precision, s32 flags) {
    char buf[20];
    const char* digits;
    u32 v;
    s32 n;
    s32 sign;
    s32 zeros;
    s32 pad;
    s32 len;

    n = 0;
    sign = 0;
    if (precision < 0) {
        precision = 0;
    }
    if (!(flags & 0x40)) {
        if (value < 0) {
            value = -value;
            sign = '-';
        } else if (flags & 2) {
            sign = '+';
        } else if (flags & 4) {
            sign = ' ';
        }
    }
    digits = (flags & 0x20) ? lbl_1_data_18F5C : lbl_1_data_18F70;
    v = (u32)value;
    do {
        buf[n] = digits[v % (u32)base];
        n += 1;
        v /= (u32)base;
    } while (v != 0 && n < 20);
    if (n == 20) {
        n -= 1;
    }
    buf[n] = 0;
    zeros = precision - n;
    len = n;
    if (precision >= n) {
        len = precision;
    }
    pad = width - len - (sign != 0);
    if (zeros < 0) {
        zeros = 0;
    }
    if (pad < 0) {
        pad = 0;
    }
    if (flags & 0x10) {
        if (zeros < pad) {
            zeros = pad;
        }
        pad = 0;
    }
    if (flags & 1) {
        pad = -pad;
    }
    while (pad > 0) {
        fn_1_13A2BC(dst, count, size, ' ');
        pad -= 1;
    }
    if (sign != 0) {
        fn_1_13A2BC(dst, count, size, sign);
    }
    while (zeros > 0) {
        fn_1_13A2BC(dst, count, size, '0');
        zeros -= 1;
    }
    while (n > 0) {
        n -= 1;
        fn_1_13A2BC(dst, count, size, buf[n]);
    }
    while (pad < 0) {
        fn_1_13A2BC(dst, count, size, ' ');
        pad += 1;
    }
}

// Floating-point conversion. Digits come from repeated decimal normalisation;
// no exponent is ever printed, whatever the conversion letter.
void fn_1_139E64(char* dst, s32* count, s32 size, s32 width, s32 precision,
                 s32 flags, double value) {
    char ibuf[0x138];
    char fbuf[0x138];
    char sign;
    double av;
    double ipart;
    double fpart;
    double scale;
    double frac;
    double f;
    s32 nint;
    s32 nfrac;
    s32 i;
    s32 fi;
    s32 zeros;
    s32 pad;

    sign = 0;
    nint = 0;
    nfrac = 0;
    if (precision < 0) {
        precision = 6;
    }
    av = value;
    if (value < 0.0) {
        av = -value;
    }
    if (value < 0.0) {
        sign = '-';
    } else if (flags & 2) {
        sign = '+';
    } else if (flags & 4) {
        sign = ' ';
    }
    if (precision > 16) {
        precision = 16;
    }
    (void)fn_1_139A64(&ipart, av);
    scale = 1.0;
    for (i = 0; i < precision; i++) {
        scale *= 10.0;
    }
    frac = (av - ipart) * scale;
    fi = (s32)frac;
    if (frac - (double)fi >= 0.5) {
        fi += 1;
    }
    fpart = (double)fi;
    if (fpart >= scale) {
        ipart += 1.0;
        fpart -= scale;
    }
    f = 0.1 * ipart;
    do {
        (void)fn_1_139A64(&ipart, f);
        nint += 1;
        ibuf[nint - 1] = lbl_1_data_18F70[(s32)(10.0 * (0.05 + (f - ipart)))];
        f = 0.1 * ipart;
    } while (ipart != 0.0 && nint < 0x137);
    if (nint == 0x137) {
        nint -= 1;
    }
    ibuf[nint] = 0;
    if (fpart != 0.0) {
        f = 0.1 * fpart;
        do {
            (void)fn_1_139A64(&fpart, f);
            nfrac += 1;
            fbuf[nfrac - 1] =
                lbl_1_data_18F70[(s32)(10.0 * (0.05 + (f - fpart)))];
            f = 0.1 * fpart;
        } while (fpart != 0.0 && nfrac < 0x137);
        if (nfrac == 0x137) {
            nfrac -= 1;
        }
    }
    fbuf[nfrac] = 0;
    zeros = precision - nfrac;
    pad = width - nint - precision - 1 - (sign != 0);
    if (zeros < 0) {
        zeros = 0;
    }
    if (pad < 0) {
        pad = 0;
    }
    if (flags & 1) {
        pad = -pad;
    }
    if ((flags & 0x10) && pad > 0) {
        if (sign != 0) {
            fn_1_13A2BC(dst, count, size, sign);
            sign = 0;
            pad -= 1;
        }
        while (pad > 0) {
            fn_1_13A2BC(dst, count, size, '0');
            pad -= 1;
        }
    }
    while (pad > 0) {
        fn_1_13A2BC(dst, count, size, ' ');
        pad -= 1;
    }
    if (sign != 0) {
        fn_1_13A2BC(dst, count, size, sign);
    }
    while (nint > 0) {
        nint -= 1;
        fn_1_13A2BC(dst, count, size, ibuf[nint]);
    }
    if (precision > 0) {
        fn_1_13A2BC(dst, count, size, '.');
        while (zeros > 0) {
            fn_1_13A2BC(dst, count, size, '0');
            zeros -= 1;
        }
        while (nfrac > 0) {
            nfrac -= 1;
            fn_1_13A2BC(dst, count, size, fbuf[nfrac]);
        }
    }
    while (pad < 0) {
        fn_1_13A2BC(dst, count, size, ' ');
        pad += 1;
    }
}
} // extern "C"
