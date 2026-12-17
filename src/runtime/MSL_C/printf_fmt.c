// printf_fmt.c: Metrowerks MSL printf helpers (double2hex, longlong2str,
// long2str, parse_format, fn_8007B464).
// retail .text 0x8007A72C-0x8007B5D0, from doldecomp/mkdd
// libs/PowerPC_EABI_Support (CC0 1.0) printf.c shapes; -inline auto,deferred
// emits functions in REVERSE definition order, so source lists them
// last-to-first (fn_8007B464 ... double2hex).
// The four named helpers are scope:local in symbols.txt; the autob callers
// reference the dtk-suffixed symbols, so they are defined under those names.
// long2str/longlong2str take print_format* (melee shape): retail reloads
// format fields in its loops, which the by-value mkdd shape hoists and
// unrolls (0x258/0x314 vs retail 0x220/0x2DC); the pointer shape is
// instruction-identical. Callers pass a pointer to a format copy either way.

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

typedef long ptrdiff_t;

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


static void fn_swap(char* a, char* b, int size)
{
	int tmp;
	int i = size + 1;

	--a;
	--b;
	while (--i != 0) {
		tmp  = a[1];
		a[1] = b[1];
		b[1] = tmp;
		++a;
		++b;
	}
}

void fn_8007B464(void* base, unsigned int count, int size, int (*cmp)(void*, void*))
{
	unsigned int i;
	unsigned int n;
	unsigned int j;
	char* p;
	char* q;
	char* parent;
	char* node;
	char* child;

	if (count < 2) {
		return;
	}

	n = count;
	i = count / 2 + 1;
	p = (char*)base + size * (i - 1);
	q = (char*)base + size * (count - 1);

	for (;;) {
		if (i > 1) {
			p -= size;
			--i;
		} else {
			fn_swap(p, q, size);
			--n;
			if (n == 1) {
				break;
			}
			q -= size;
		}

		j    = i;
		node = (char*)base + size * (i - 1);

		for (;;) {
			if (2 * j > n) {
				break;
			}
			j *= 2;
			parent = node;
			node   = (char*)base + size * (j - 1);

			if (j < n) {
				child = node + size;

				if (cmp(node, child) < 0) {
					node = child;
					++j;
				}
			}

			if (cmp(parent, node) >= 0) {
				break;
			}
			fn_swap(parent, node, size);
		}
	}
}

const char* parse_format_8007AF60(const char* format_string, va_list* arg, print_format* format)
{
	print_format f;
	const char* s = format_string;
	int c;
	int flag_found;
	f.justification_options = right_justification;
	f.sign_options          = only_minus;
	f.precision_specified   = 0;
	f.alternate_form        = 0;
	f.argument_options      = normal_argument;
	f.field_width           = 0;
	f.precision             = 0;

	if ((c = *++s) == '%') {
		f.conversion_char = c;
		*format           = f;
		return ((const char*)s + 1);
	}

	for (;;) {
		flag_found = 1;

		switch (c) {
		case '-':
			f.justification_options = left_justification;
			break;
		case '+':
			f.sign_options = sign_always;
			break;
		case ' ':
			if (f.sign_options != sign_always) {
				f.sign_options = space_holder;
			}
			break;
		case '#':
			f.alternate_form = 1;
			break;
		case '0':
			if (f.justification_options != left_justification) {
				f.justification_options = zero_fill;
			}
			break;
		default:
			flag_found = 0;
			break;
		}

		if (flag_found) {
			c = *++s;
		} else {
			break;
		}
	}

	if (c == '*') {
		if ((f.field_width = va_arg(*arg, int)) < 0) {
			f.justification_options = left_justification;
			f.field_width           = -f.field_width;
		}

		c = *++s;
	} else {
		while (_isdigit(c)) {
			f.field_width = (f.field_width * 10) + (c - '0');
			c             = *++s;
		}
	}

	if (f.field_width > 509) {
		f.conversion_char = 0xFF;
		*format           = f;
		return ((const char*)s + 1);
	}

	if (c == '.') {
		f.precision_specified = 1;

		if ((c = *++s) == '*') {
			if ((f.precision = va_arg(*arg, int)) < 0) {
				f.precision_specified = 0;
			}

			c = *++s;
		} else {
			while (_isdigit(c)) {
				f.precision = (f.precision * 10) + (c - '0');
				c           = *++s;
			}
		}
	}

	flag_found = 1;

	switch (c) {
	case 'h':
		f.argument_options = short_argument;

		if (s[1] == 'h') {
			f.argument_options = char_argument;
			c                  = *++s;
		}

		break;

	case 'l':
		f.argument_options = long_argument;

		if (s[1] == 'l') {
			f.argument_options = long_long_argument;
			c                  = *++s;
		}

		break;

	case 'L':
		f.argument_options = long_double_argument;
		break;
	default:
		flag_found = 0;
		break;
	}

	if (flag_found) {
		c = *++s;
	}

	f.conversion_char = c;

	switch (c) {
	case 'd':
	case 'i':
	case 'u':
	case 'o':
	case 'x':
	case 'X':
		if (f.argument_options == long_double_argument) {
			f.conversion_char = 0xFF;
			break;
		}

		if (!f.precision_specified) {
			f.precision = 1;
		} else if (f.justification_options == zero_fill) {
			f.justification_options = right_justification;
		}
		break;

	case 'f':
	case 'F':
		if (f.argument_options == short_argument || f.argument_options == long_long_argument) {
			f.conversion_char = 0xFF;
			break;
		}

		if (!f.precision_specified) {
			f.precision = 6;
		}
		break;

	case 'a':
	case 'A':
		if (!f.precision_specified) {
			f.precision = 0xD;
		}

		if (f.argument_options == short_argument || f.argument_options == long_long_argument || f.argument_options == char_argument) {
			f.conversion_char = 0xFF;
		}

		break;

	case 'g':
	case 'G':
		if (!f.precision) {
			f.precision = 1;
		}

	case 'e':
	case 'E':
		if (f.argument_options == short_argument || f.argument_options == long_long_argument || f.argument_options == char_argument) {
			f.conversion_char = 0xFF;
			break;
		}

		if (!f.precision_specified) {
			f.precision = 6;
		}
		break;

	case 'p':
		f.conversion_char  = 'x';
		f.alternate_form   = 1;
		f.argument_options = long_argument;
		f.precision        = 8;
		break;

	case 'c':
		if (f.argument_options == long_argument) {
			f.argument_options = wchar_argument;
		} else {
			if (f.precision_specified || f.argument_options != normal_argument) {
				f.conversion_char = 0xFF;
			}
		}

		break;

	case 's':
		if (f.argument_options == long_argument) {
			f.argument_options = wchar_argument;
		} else {
			if (f.argument_options != normal_argument) {
				f.conversion_char = 0xFF;
			}
		}

		break;

	case 'n':
		if (f.argument_options == long_double_argument) {
			f.conversion_char = 0xFF;
		}

		break;

	default:
		f.conversion_char = 0xFF;
		break;
	}

	*format = f;
	return ((const char*)s + 1);
}

char* long2str_8007AD40(long num, char* buff, print_format* format)
{
	unsigned long unsigned_num, base;
	char* p;
	int n, digits;
	int minus    = 0;
	unsigned_num = num;
	minus        = 0;

	p      = buff;
	*--p   = 0;
	digits = 0;

	if (!num && !format->precision && !(format->alternate_form && format->conversion_char == 'o')) {
		return p;
	}

	switch (format->conversion_char) {
	case 'd':
	case 'i':
		base = 10;

		if (num < 0) {
			unsigned_num = -unsigned_num;
			minus        = 1;
		}
		break;

	case 'o':
		base                = 8;
		format->sign_options = only_minus;
		break;

	case 'u':
		base                = 10;
		format->sign_options = only_minus;
		break;

	case 'x':
	case 'X':
		base                = 16;
		format->sign_options = only_minus;
		break;
	}

	do {
		n = unsigned_num % base;
		unsigned_num /= base;

		if (n < 10) {
			n += '0';
		} else {
			n -= 10;

			if (format->conversion_char == 'x') {
				n += 'a';
			} else {
				n += 'A';
			}
		}

		*--p = n;
		++digits;
	} while (unsigned_num != 0);

	if (base == 8 && format->alternate_form && *p != '0') {
		*--p = '0';
		++digits;
	}

	if (format->justification_options == zero_fill) {
		format->precision = format->field_width;

		if (minus || format->sign_options != only_minus)
			--format->precision;

		if (base == 16 && format->alternate_form)
			format->precision -= 2;
	}

	if (buff - p + format->precision > 509)
		return (0);

	while (digits < format->precision) {
		*--p = '0';
		++digits;
	}

	if (base == 16 && format->alternate_form) {
		*--p = format->conversion_char;
		*--p = '0';
	}

	if (minus) {
		*--p = '-';
	} else if (format->sign_options == sign_always) {
		*--p = '+';
	} else if (format->sign_options == space_holder) {
		*--p = ' ';
	}

	return p;
}

char* longlong2str_8007AA64(long long num, char* pBuf, print_format* format)
{
	unsigned long long unsigned_num, base;
	char* p;
	int n, digits;
	int minus    = 0;
	unsigned_num = num;
	minus        = 0;
	p            = pBuf;
	*--p         = 0;
	digits       = 0;

	if (!num && !format->precision && !(format->alternate_form && format->conversion_char == 'o')) {
		return p;
	}

	switch (format->conversion_char) {
	case 'd':
	case 'i':
		base = 10;

		if (num < 0) {
			unsigned_num = -unsigned_num;
			minus        = 1;
		}
		break;
	case 'o':
		base             = 8;
		format->sign_options = only_minus;
		break;
	case 'u':
		base             = 10;
		format->sign_options = only_minus;
		break;
	case 'x':
	case 'X':
		base             = 16;
		format->sign_options = only_minus;
		break;
	}

	do {
		n = unsigned_num % base;
		unsigned_num /= base;

		if (n < 10) {
			n += '0';
		} else {
			n -= 10;
			if (format->conversion_char == 'x') {
				n += 'a';
			} else {
				n += 'A';
			}
		}

		*--p = n;
		++digits;
	} while (unsigned_num != 0);

	if (base == 8 && format->alternate_form && *p != '0') {
		*--p = '0';
		++digits;
	}

	if (format->justification_options == zero_fill) {
		format->precision = format->field_width;

		if (minus || format->sign_options != only_minus) {
			--format->precision;
		}

		if (base == 16 && format->alternate_form) {
			format->precision -= 2;
		}
	}

	if (pBuf - p + format->precision > 509) {
		return 0;
	}

	while (digits < format->precision) {
		*--p = '0';
		++digits;
	}

	if (base == 16 && format->alternate_form) {
		*--p = format->conversion_char;
		*--p = '0';
	}

	if (minus) {
		*--p = '-';
	} else if (format->sign_options == sign_always) {
		*--p = '+';
	} else if (format->sign_options == space_holder) {
		*--p = ' ';
	}

	return p;
}

char* double2hex_8007A72C(long double num, char* buff, print_format format)
{
	char *p, *q;
	char working_byte;
	long double ld;
	short* sptr;
	short snum;
	long exp;
	print_format exp_format;
	int hex_precision;
	decform form;
	decimal dec;

	p    = buff;
	ld   = num;
	sptr = (short*)&ld;

	if (format.precision > 509) {
		return 0;
	}

	form.style  = (char)0;
	form.digits = 0x20;
	__num2dec(&form, num, &dec);

	if (*dec.sig.text == 'I') {
		if (*sptr & 0x8000) {
			p = buff - 5;
			if (format.conversion_char == 'A')
				strcpy(p, "-INF");
			else
				strcpy(p, "-inf");
		} else {
			p = buff - 4;
			if (format.conversion_char == 'A')
				strcpy(p, "INF");
			else
				strcpy(p, "inf");
		}

		return p;
	} else if (*dec.sig.text == 'N') {
		if (*(char*)&num & 0x80) {
			p = buff - 5;
			if (format.conversion_char == 'A')
				strcpy(p, "-NAN");
			else
				strcpy(p, "-nan");
		} else {
			p = buff - 4;
			if (format.conversion_char == 'A')
				strcpy(p, "NAN");
			else
				strcpy(p, "nan");
		}

		return p;
	}

	exp_format.justification_options = right_justification;
	exp_format.sign_options          = sign_always;
	exp_format.precision_specified   = 0;
	exp_format.alternate_form        = 0;
	exp_format.argument_options      = normal_argument;
	exp_format.field_width           = 0;
	exp_format.precision             = 1;
	exp_format.conversion_char       = 'd';

	snum = (*sptr & 0x7ff0) >> 4;

	exp = snum - 0x3FF;

	p = long2str_8007AD40(exp, buff, &exp_format);
	if (format.conversion_char == 'a')
		*--p = 'p';
	else
		*--p = 'P';

	q = (char*)&num;

	for (hex_precision = format.precision; hex_precision >= 1; --hex_precision) {
		working_byte = *(q + (hex_precision / 2) + 1);
		if (hex_precision % 2)
			working_byte = working_byte & 0x0f;
		else
			working_byte = (working_byte >> 4) & 0x0f;

		if (working_byte < 10) {
			working_byte += '0';
		} else {
			working_byte -= 10;

			if (format.conversion_char == 'a') {
				working_byte += 'a';
			} else {
				working_byte += 'A';
			}
		}

		*--p = working_byte;
	}

	if (format.precision || format.alternate_form) {
		*--p = '.';
	}

	*--p = '1';

	if (format.conversion_char == 'a') {
		*--p = 'x';
	} else {
		*--p = 'X';
	}

	*--p = '0';

	if (*sptr & 0x8000) {
		*--p = '-';
	} else if (format.sign_options == sign_always) {
		*--p = '+';
	} else if (format.sign_options == space_holder) {
		*--p = ' ';
	}

	return p;
}
