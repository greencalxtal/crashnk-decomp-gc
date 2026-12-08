// printf_v.c: Metrowerks MSL/runtime unit transferred from
// doldecomp/mkdd libs/PowerPC_EABI_Support (CC0 1.0).
// retail .text 0x8007947C-0x800795F4 (vprintf, fprintf), byte-identical with the mkdd_runtime flag variant.
// -inline auto,deferred emits functions in REVERSE definition order: the
// source lists them last-to-first (fprintf, vprintf).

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

extern void* __FileWrite(void* pFile, const char* pBuffer, size_t char_num);
extern int __pformatter(void* (*WriteProc)(void*, const char*, size_t), void* arg, const char* fmt, va_list a);

int fprintf(FILE* file, const char* format, ...)
{
	int ret;
	va_list args;

	if (fwide(file, -1) >= 0) {
		return -1;
	}

	__begin_critical_region(stdin_access);
	
	va_start(args, format);
	ret = __pformatter(&__FileWrite, file, format, args);
	va_end(args);
	__end_critical_region(stdin_access);
	return ret;
}

int vprintf(const char* pFormat, va_list arg)
{
	int ret;

	if (fwide(stdout, -1) >= 0) {
		return -1;
	}

	__begin_critical_region(stdin_access);
	ret = __pformatter(&__FileWrite, (void*)stdout, pFormat, arg);
	__end_critical_region(stdin_access);
	return ret;
}
