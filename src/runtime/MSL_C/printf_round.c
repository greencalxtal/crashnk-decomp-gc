// printf_round.c: Metrowerks MSL/runtime unit transferred from
// doldecomp/mkdd libs/PowerPC_EABI_Support (CC0 1.0).
// retail .text 0x8007A600-0x8007A72C (round_decimal), byte-identical with the mkdd_runtime flag variant.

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

void round_decimal(decimal* dec, int new_length)
{
	char c;
	char* p;
	int carry;

	if (new_length < 0) {
	return_zero:
		dec->exp        = 0;
		dec->sig.length = 1;
		*dec->sig.text  = '0';
		return;
	}

	if (new_length >= dec->sig.length) {
		return;
	}

	p = (char*)dec->sig.text + new_length + 1;
	c = *--p - '0';

	if (c == 5) {
		char* q = &((char*)dec->sig.text)[dec->sig.length];

		while (--q > p && *q == '0')
			;
		carry = (q == p) ? p[-1] & 1 : 1;
	} else {
		carry = (c > 5);
	}

	while (new_length != 0) {
		c = *--p - '0' + carry;

		if ((carry = (c > 9)) != 0 || c == 0) {
			--new_length;
		} else {
			*p = c + '0';
			break;
		}
	}

	if (carry != 0) {
		dec->exp += 1;
		dec->sig.length = 1;
		*dec->sig.text  = '1';
		return;
	} else if (new_length == 0) {
		goto return_zero;
	}

	dec->sig.length = new_length;
}

