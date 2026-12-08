// printf_io.c: Metrowerks MSL/runtime unit transferred from
// doldecomp/mkdd libs/PowerPC_EABI_Support (CC0 1.0).
// retail .text 0x80079224-0x800793F0 (sprintf, vsprintf, vsnprintf), byte-identical with the mkdd_runtime flag variant; __pformatter and the float-formatting core drifted and stay in the auto blob.
// -inline auto,deferred emits functions in REVERSE definition order: the
// source lists them last-to-first (vsnprintf, vsprintf, sprintf).

#include "PowerPC_EABI_Support/MSL_C/MSL_Common/stdio_api.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_fp.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/secure_error.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/critical_regions.h"
#include "ctype.h"
#include "math.h"
#include "mem.h"
#include "stdarg.h"
#include "string.h"
#include "stdio.h"
#include "stdlib.h"

#define TARGET_FLOAT_BITS           64
#define TARGET_FLOAT_BYTES          (TARGET_FLOAT_BITS / 8)
#define TARGET_FLOAT_MAX_EXP        LDBL_MAX_EXP
#define TARGET_FLOAT_MANT_DIG       LDBL_MANT_DIG
#define TARGET_FLOAT_IMPLICIT_J_BIT 1
#define TARGET_FLOAT_MANT_BITS      (TARGET_FLOAT_MANT_DIG - TARGET_FLOAT_IMPLICIT_J_BIT)
#define TARGET_FLOAT_EXP_BITS       (TARGET_FLOAT_BITS - TARGET_FLOAT_MANT_BITS - 1)

typedef long long intmax_t;

#define PTRDIFF __typeof__((char*)0 - (char*)0)
typedef PTRDIFF ptrdiff_t;

enum justification_options { left_justification, right_justification, zero_fill };

enum sign_options { only_minus, sign_always, space_holder };

enum argument_options {
	normal_argument,
	char_argument,
	short_argument,
	long_argument,
	long_long_argument,
	long_double_argument,
	wchar_argument
};

typedef struct {
	unsigned char justification_options; // _0
	unsigned char sign_options;          // _1
	unsigned char precision_specified;   // _2
	unsigned char alternate_form;        // _3
	unsigned char argument_options;      // _4
	unsigned char conversion_char;       // _5
	int field_width;                     // _8
	int precision;                       // _C
} print_format;

extern void* __StringWrite(void* pCtrl, const char* pBuffer, size_t char_num);
extern void* __FileWrite(void* pFile, const char* pBuffer, size_t char_num);
extern int __pformatter(void* (*WriteProc)(void*, const char*, size_t), void* arg, const char* fmt, va_list a);
extern void round_decimal(decimal* dec, int new_length);

int vsnprintf(char* s, size_t n, const char* format, va_list arg)
{
	int end;
	__OutStrCtrl osc;
	osc.CharStr      = s;
	osc.MaxCharCount = n;
	osc.CharsWritten = 0;

	end = __pformatter(&__StringWrite, &osc, format, arg);

	if (s) {
		s[(end < n) ? end : n - 1] = '\0';
	}

	return end;
}

int vsprintf(char* s, const char* format, va_list arg) { return vsnprintf(s, 0xFFFFFFFF, format, arg); }

int sprintf(char* s, const char* format, ...)
{
	va_list args;
	va_start(args, format);
	return vsnprintf(s, 0xFFFFFFFF, format, args);
}
