// runtime unit .text 0x8007CCE8-0x8007DE3C: MSL atof (fn_8007CCE8), strtod (fn_8007CD74) and
// __strtold (fn_8007CE30), the float scanner that sscanf also calls (scanf.c / runtime_8007b74c.cpp).
// Equivalent, not byte-matched: the state machine follows the retail transitions (the states keep
// their retail codes), digits go through __dec2num as in retail, the hex mantissa is converted
// by one double rounding.

// The MSL headers declare their C symbols (__StringRead, __dec2num) without extern "C".
extern "C" {
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_fp.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ctype_api.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/stdio_api.h"
#include "ctype.h"
#include "errno.h"
#include "math.h"

// retail: the locale decimal point is the string this pointer names
extern char* lbl_801FE310[];
}

typedef unsigned long long u64_t;

// Scanner states (retail r15 codes).
enum {
	S_START = 0x001,
	S_INT0  = 0x002, // no digit yet, '.' or a digit expected
	S_ZERO  = 0x004, // leading zeros skipped
	S_INT   = 0x008,
	S_DOT   = 0x010, // '.' before any digit
	S_FRAC  = 0x020,
	S_MANT  = 0x040, // mantissa ended, looking for 'e'
	S_E     = 0x080,
	S_ESIGN = 0x100,
	S_EZERO = 0x200,
	S_EXP   = 0x400,
	S_DONE  = 0x800,
	S_FAIL  = 0x1000,
	S_HEX   = 0x8000
};

// Hex sub-states (retail r31 codes).
enum {
	H_X     = 0x01, // "0x" seen, the 'x' is still the lookahead
	H_ZERO  = 0x02,
	H_INT   = 0x04,
	H_FRAC  = 0x08,
	H_P     = 0x10,
	H_PSIGN = 0x20,
	H_PNONE = 0x40,
	H_PZERO = 0x80,
	H_PEXP  = 0x100
};

#define FETCH()         ReadProc(ReadProcArg, 0, __GetAChar)
#define UPPER(ch)       ((ch) == -1 ? -1 : (int)__upper_map[(unsigned char)(ch)])
#define CTYPE(ch)       (__ctype_map[(unsigned char)(ch)])
#define IS_DIGIT(ch)    (CTYPE(ch) & __digit)
#define IS_HEXDIGIT(ch) (CTYPE(ch) & __hex_digit)
#define DBL_MIN_VAL     2.2250738585072014e-308
#define DBL_MAX_VAL     1.7976931348623157e+308

// Multiplies by 2^e; a scale that leaves the double range returns inf or 0.
static double scale2(double v, int e)
{
	while (e > 0 && v < (double)INFINITY) {
		v *= 2.0;
		e--;
	}
	while (e < 0 && v > 0.0) {
		v *= 0.5;
		e++;
	}
	return v;
}

// Adds one hex nibble. Leading zeros are not stored; at most 16 nibbles are kept and the
// binary exponent follows every nibble that is dropped or fractional.
static void hex_add(u64_t* mant, int* nst, int* bshift, int d, int frac)
{
	if (*mant == 0 && d == 0) {
		if (frac) {
			*bshift -= 4;
		}
	} else if (*nst < 16) {
		*mant = *mant * 16 + (u64_t)d;
		(*nst)++;
		if (frac) {
			*bshift -= 4;
		}
	} else if (!frac) {
		*bshift += 4;
	}
}

extern "C" double fn_8007CE30(int max_width, int (*ReadProc)(void*, int, int), void* ReadProcArg, int* chars_scanned,
                              int* overflow)
{
	int n = 1;  // r30: fetched characters that count against max_width (lookahead included)
	int ws = 0; // r29: leading white space fetched
	int c;
	int state = S_START;
	int hs = 0;
	int neg = 0, sign = 0, expneg = 0, hexneg = 0, ishex = 0;
	int ndig = 0, shift = 0, ex = 0;
	char text[20];
	u64_t mant = 0;
	int nst = 0, bshift = 0;
	int ok;
	int dp;
	double v;

	*overflow = 0;
	dp = *lbl_801FE310[0];
	c = FETCH();

	for (;;) {
		if (n > max_width || c == -1 || (state & (S_FAIL | S_DONE))) {
			break;
		}

		switch (state) {
		case S_START:
			if (_isspace(c)) {
				ws++;
				c = FETCH();
			} else if (c == '+' || c == '-') {
				if (c == '-') {
					neg = 1;
				}
				sign = 1;
				n++;
				c = FETCH();
			} else if (UPPER(c) == 'I') {
				// "inf" or "infinity"; the lookahead after the keyword is consumed, not ungot.
				int k = 1;
				n++;
				c = FETCH();
				while (k < 8 && UPPER(c) == "INFINITY"[k]) {
					k++;
					n++;
					c = FETCH();
				}
				if (k == 3 || k == 8) {
					*chars_scanned = k + ws + sign;
					return neg ? -INFINITY : (double)INFINITY;
				}
				state = S_FAIL;
			} else if (UPPER(c) == 'N') {
				// "nan" or "nan(n-char-sequence)"
				int k = 1, m = 0;
				n++;
				c = FETCH();
				while (k < 4 && UPPER(c) == "NAN("[k]) {
					k++;
					n++;
					c = FETCH();
				}
				if (k == 3) {
					*chars_scanned = 3 + ws + sign;
					return neg ? -NAN : (double)NAN;
				}
				if (k == 4) {
					while (m < 0x20 && (CTYPE(c) & (__digit | __letter))) {
						m++;
						n++;
						c = FETCH();
					}
					if (c == ')') {
						*chars_scanned = 4 + m + 1 + ws + sign;
						return neg ? -NAN : (double)NAN;
					}
				}
				state = S_FAIL;
			} else {
				state = S_INT0;
			}
			break;

		case S_INT0:
			if (c == dp) {
				n++;
				c = FETCH();
				state = S_DOT;
			} else if (IS_DIGIT(c)) {
				if (c == '0') {
					n++;
					c = FETCH();
					if (UPPER(c) == 'X') {
						state = S_HEX;
						hs = H_X;
						ishex = 1;
					} else {
						state = S_ZERO;
					}
				} else {
					state = S_INT;
				}
			} else {
				state = S_FAIL;
			}
			break;

		case S_ZERO:
			if (c == '0') {
				n++;
				c = FETCH();
			} else {
				state = S_INT;
			}
			break;

		case S_INT:
			if (IS_DIGIT(c)) {
				if (ndig < 20) {
					text[ndig++] = (char)c;
				} else {
					shift++;
				}
				n++;
				c = FETCH();
			} else if (c == dp) {
				n++;
				c = FETCH();
				state = S_FRAC;
			} else {
				state = S_MANT;
			}
			break;

		case S_DOT:
			if (IS_DIGIT(c)) {
				state = S_FRAC;
			} else {
				state = S_FAIL;
			}
			break;

		case S_FRAC:
			if (IS_DIGIT(c)) {
				if (ndig < 20) {
					if (!(c == '0' && ndig == 0)) {
						text[ndig++] = (char)c;
					}
					shift--;
				}
				n++;
				c = FETCH();
			} else {
				state = S_MANT;
			}
			break;

		case S_MANT:
			if (UPPER(c) == 'E') {
				state = S_E;
				n++;
				c = FETCH();
			} else {
				state = S_DONE;
			}
			break;

		case S_E:
			if (c == '+') {
				n++;
				c = FETCH();
			} else if (c == '-') {
				expneg = 1;
				n++;
				c = FETCH();
			}
			state = S_ESIGN;
			break;

		case S_ESIGN:
			if (IS_DIGIT(c)) {
				if (c == '0') {
					state = S_EZERO;
					n++;
					c = FETCH();
				} else {
					state = S_EXP;
				}
			} else {
				state = S_FAIL;
			}
			break;

		case S_EZERO:
			if (c == '0') {
				n++;
				c = FETCH();
			} else {
				state = S_EXP;
			}
			break;

		case S_EXP:
			if (IS_DIGIT(c)) {
				ex = ex * 10 + (c - '0');
				if (ex > 0x7FFF) {
					*overflow = 1;
				}
				n++;
				c = FETCH();
			} else {
				state = S_DONE;
			}
			break;

		case S_HEX:
			switch (hs) {
			case H_X:
				n++;
				c = FETCH();
				hs = H_ZERO;
				break;
			case H_ZERO:
				if (c == '0') {
					n++;
					c = FETCH();
				} else {
					hs = H_INT;
				}
				break;
			case H_INT:
				if (IS_HEXDIGIT(c)) {
					hex_add(&mant, &nst, &bshift, IS_DIGIT(c) ? c - '0' : UPPER(c) - 'A' + 10, 0);
					n++;
					c = FETCH();
				} else if (c == dp) {
					n++;
					c = FETCH();
					hs = H_FRAC;
				} else {
					hs = H_P;
				}
				break;
			case H_FRAC:
				if (IS_HEXDIGIT(c)) {
					hex_add(&mant, &nst, &bshift, IS_DIGIT(c) ? c - '0' : UPPER(c) - 'A' + 10, 1);
					n++;
					c = FETCH();
				} else {
					hs = H_P;
				}
				break;
			case H_P:
				if (UPPER(c) == 'P') {
					n++;
					c = FETCH();
					hs = H_PSIGN;
				} else {
					state = S_DONE;
				}
				break;
			case H_PSIGN:
				if (c == '-') {
					hexneg = 1;
					n++;
					c = FETCH();
				} else if (c == '+') {
					n++;
					c = FETCH();
				} else {
					// retail ungets the character and fetches it again
					ReadProc(ReadProcArg, c, __UngetAChar);
					n++;
					c = FETCH();
				}
				hs = H_PNONE;
				break;
			case H_PNONE:
				if (!IS_DIGIT(c)) {
					state = S_FAIL;
				} else if (c == '0') {
					n++;
					c = FETCH();
					hs = H_PZERO;
				} else {
					hs = H_PEXP;
				}
				break;
			case H_PZERO:
				if (c == '0') {
					n++;
					c = FETCH();
				} else {
					hs = H_PEXP;
				}
				break;
			case H_PEXP:
				if (IS_DIGIT(c)) {
					ex = ex * 10 + (c - '0');
					if (ex > 0x7FFF) {
						*overflow = 1;
					}
					n++;
					c = FETCH();
				} else {
					state = S_DONE;
				}
				break;
			}
			break;

		default:
			state = S_FAIL;
			break;
		}
	}

	ok = (state == S_DONE || state == S_INT || state == S_ZERO || state == S_FRAC || state == S_EZERO ||
	      state == S_EXP);
	if (ishex) {
		ok = (state == S_DONE);
	}

	// unget before the value is computed: v must not stay live across this call
	*chars_scanned = ok ? n + ws - 1 : 0;
	ReadProc(ReadProcArg, c, __UngetAChar);

	if (ishex) {
		int bexp = bshift + (hexneg ? -ex : ex);
		if (*overflow) {
			v = expneg ? 0.0 : (neg ? -(double)INFINITY : (double)INFINITY);
		} else if (mant == 0) {
			v = 0.0;
		} else {
			// by halves: the retail DOL has no __cvt_ull_dbl; the sum rounds once
			v = scale2((double)(unsigned long)(mant >> 32) * 4294967296.0 + (double)(unsigned long)mant, bexp);
			if (v < DBL_MIN_VAL) {
				*overflow = 1;
			}
			if (v > DBL_MAX_VAL) {
				*overflow = 1;
				v = INFINITY;
			}
			if (neg) {
				v = -v;
			}
		}
	} else {
		int e;
		while (ndig > 0 && text[ndig - 1] == '0') {
			ndig--;
			shift++;
		}
		e = (expneg ? -ex : ex) + shift;
		if (e < -0x8000 || e > 0x7FFF) {
			*overflow = 1;
		}
		if (*overflow) {
			v = expneg ? 0.0 : (neg ? -(double)INFINITY : (double)INFINITY);
		} else {
			decimal d = {};
			int i;
			d.exp = (s16)e;
			d.sig.length = (u8)ndig;
			for (i = 0; i < ndig; i++) {
				d.sig.text[i] = (u8)text[i];
			}
			v = __dec2num(&d);
			if (v != 0.0 && v < DBL_MIN_VAL) {
				*overflow = 1;
			}
			if (v > DBL_MAX_VAL) {
				*overflow = 1;
				v = INFINITY;
			}
			if (ok && neg) {
				v = -v;
			}
		}
	}

	return v;
}

extern "C" double fn_8007CCE8(const char* str)
{
	__InStrCtrl isc;
	int count, overflow;
	double v;

	isc.NextChar = (char*)str;
	isc.NullCharDetected = 0;

	v = fn_8007CE30(0x7FFFFFFF, &__StringRead, (void*)&isc, &count, &overflow);
	// ERANGE for an overflow flag, or a nonzero result outside [DBL_MIN, DBL_MAX] (NaN passes)
	if (overflow || (v != 0.0 && ((v < 0.0 ? -v : v) < DBL_MIN_VAL || (v < 0.0 ? -v : v) > DBL_MAX_VAL))) {
		errno = ERANGE;
	}
	return v;
}

extern "C" double fn_8007CD74(const char* str, char** end)
{
	__InStrCtrl isc;
	int count, overflow;
	double v;

	isc.NextChar = (char*)str;
	isc.NullCharDetected = 0;

	v = fn_8007CE30(0x7FFFFFFF, &__StringRead, (void*)&isc, &count, &overflow);
	if (end) {
		*end = (char*)str + count;
	}
	// ERANGE for an overflow flag, or a nonzero result outside [DBL_MIN, DBL_MAX] (NaN passes)
	if (overflow || (v != 0.0 && ((v < 0.0 ? -v : v) < DBL_MIN_VAL || (v < 0.0 ? -v : v) > DBL_MAX_VAL))) {
		errno = ERANGE;
	}
	return v;
}
