// runtime unit .text 0x8007B74C-0x8007C640: MSL scanf engine. __sformatter (0x8007B74C,
// 2476 B) and its conversion-spec parser fn_8007C0F8 (0x8007C0F8, 1352 B).
// Equivalent, not byte-matched: control flow and side effects traced from the retail asm.
// The jump table at 0x801FE578 maps conversion letters E..x to the groups below.

#include "ctype.h"
#include "stdarg.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/stdio_api.h"

enum argument_options {
	normal_argument,
	char_argument,
	short_argument,
	long_argument,
	long_long_argument,
	double_argument,
	long_double_argument,
	wchar_argument
};

typedef unsigned char char_map[32];

typedef struct {
	unsigned char suppress_assignment;
	unsigned char field_width_specified;
	unsigned char argument_options;
	unsigned char conversion_char;
	int field_width;
	char_map char_set;
} scan_format;

extern "C" {
// retail helpers, called by their symbols.txt names (drifted from MSL names)
int fn_80078BC8(void* dst, const void* src, int n);
double fn_8007CE30(int max_width, int (*ReadProc)(void*, int, int), void* ReadProcArg, int* chars_scanned, int* overflow);
unsigned long __strtoul(int base, int max_width, int (*ReadProc)(void*, int, int), void* ReadProcArg, int* chars_scanned,
                        int* negative, int* overflow);
unsigned long long fn_8007E158(int base, int max_width, int (*ReadProc)(void*, int, int), void* ReadProcArg, int* chars_scanned,
                               int* negative, int* overflow);
}

#define GET_CHAR() ReadProc(ReadProcArg, 0, __GetAChar)
#define UNGET_CHAR(c) ReadProc(ReadProcArg, (signed char)(c), __UngetAChar)

static void set_bit(unsigned char* map, int ch)
{
	map[(unsigned char)ch >> 3] |= (unsigned char)(1 << (ch & 7));
}

// Parses one %-spec starting at the '%'. Writes the spec to *out and returns the next format char.
extern "C" const char* fn_8007C0F8(const char* format, scan_format* out)
{
	scan_format f = { 0, 0, 0, 0, 0x7FFFFFFF, { 0 } };
	const char* p = format;
	int c = (signed char)*++p;

	if (c == '%') {
		f.conversion_char = '%';
		*out = f;
		return p + 1;
	}
	if (c == '*') {
		f.suppress_assignment = 1;
		c = (signed char)*++p;
	}
	if (_isdigit(c)) {
		f.field_width = 0;
		do {
			f.field_width = f.field_width * 10 + (c - '0');
			c = (signed char)*++p;
		} while (_isdigit(c));
		if (f.field_width == 0) {
			f.conversion_char = 0xFF;
			*out = f;
			return p + 1;
		}
		f.field_width_specified = 1;
	}

	if (c == 'h') {
		f.argument_options = short_argument;
		if ((signed char)p[1] == 'h') {
			f.argument_options = char_argument;
			p++;
		}
		c = (signed char)*++p;
	} else if (c == 'l') {
		f.argument_options = long_argument;
		if ((signed char)p[1] == 'l') {
			f.argument_options = long_long_argument;
			p++;
		}
		c = (signed char)*++p;
	} else if (c == 'L') {
		f.argument_options = long_double_argument;
		c = (signed char)*++p;
	}

	f.conversion_char = (unsigned char)c;
	switch (c) {
	case 'X': case 'd': case 'i': case 'o': case 'u': case 'x':
		if (f.argument_options == long_double_argument) {
			f.conversion_char = 0xFF;
		}
		break;
	case 'E': case 'G': case 'a': case 'e': case 'f': case 'g':
		if (f.argument_options == char_argument || f.argument_options == short_argument || f.argument_options == long_long_argument) {
			f.conversion_char = 0xFF;
		} else if (f.argument_options == long_argument) {
			f.argument_options = double_argument;
		}
		break;
	case 'p':
		f.argument_options = long_argument;
		f.conversion_char = 'x';
		break;
	case 'c':
	case 's':
	case '[':
		if (f.argument_options == long_argument) {
			f.argument_options = wchar_argument;
		} else if (f.argument_options != normal_argument) {
			f.conversion_char = 0xFF;
		}
		if (c == 's') {
			// %s: every byte except the isspace() characters
			for (int i = 0; i < 32; i++) {
				f.char_set[i] = 0xFF;
			}
			f.char_set[1] = 0xC1;
			f.char_set[4] = 0xFE;
		} else if (c == '[') {
			int r10 = (signed char)*++p;
			int negate = 0;
			if (r10 == '^') {
				r10 = (signed char)*++p;
				negate = 1;
			}
			if (r10 == ']') {
				set_bit(f.char_set, ']');
				r10 = (signed char)*++p;
			}
			while (r10 != 0 && r10 != ']') {
				set_bit(f.char_set, r10);
				if ((signed char)p[1] == '-') {
					int last = (signed char)p[2];
					if (last != 0 && last != ']') {
						for (int k = r10 + 1; k <= last; k++) {
							set_bit(f.char_set, k);
						}
						p += 3;
						r10 = (signed char)*p;
						continue;
					}
				}
				r10 = (signed char)*++p;
			}
			if (r10 == 0) {
				f.conversion_char = 0xFF;
			} else if (negate) {
				for (int i = 0; i < 32; i++) {
					f.char_set[i] = (unsigned char)~f.char_set[i];
				}
			}
		}
		break;
	case 'n':
		break;
	default:
		f.conversion_char = 0xFF;
		break;
	}

	*out = f;
	return p + 1;
}

extern "C" int __sformatter(int (*ReadProc)(void*, int, int), void* ReadProcArg, const char* format_str, va_list arg)
{
	int ch;
	int in;
	int last;
	int ret_val = 0;      // assignments made
	int conversions = 0;  // directives processed
	int chars_read = 0;   // input characters consumed (for %n)
	int nchars;
	int neg;
	int ovf;
	scan_format fmt;
	void* dest;

	for (;;) {
		ch = (signed char)*format_str;
		if (ch == 0) {
			break;
		}

		if (_isspace(ch)) {
			do {
				format_str++;
			} while (_isspace((unsigned char)*format_str));
			for (;;) {
				in = GET_CHAR();
				if (!_isspace((unsigned char)in)) {
					break;
				}
				chars_read++;
			}
			UNGET_CHAR(in);
			continue;
		}

		if (ch != '%') {
			in = GET_CHAR();
			if ((int)(unsigned char)ch == (int)(signed char)in) {
				chars_read++;
				format_str++;
				continue;
			}
			UNGET_CHAR(in);
			goto end;
		}

		format_str = fn_8007C0F8(format_str, &fmt);
		dest = 0;
		if (fmt.suppress_assignment == 0 && fmt.conversion_char != '%') {
			dest = va_arg(arg, void*);
		}

		if (fmt.conversion_char != 'n') {
			if (ReadProc(ReadProcArg, 0, __TestForError) != 0) {
				goto end;
			}
		}

		switch (fmt.conversion_char) {
		case '%': {
			in = GET_CHAR();
			while (_isspace((unsigned char)in)) {
				chars_read++;
				in = GET_CHAR();
			}
			if ((signed char)in != '%') {
				UNGET_CHAR(in);
				goto end;
			}
			chars_read++;
			break;
		}

		case 'c': {
			if (!fmt.field_width_specified) {
				fmt.field_width = 1;
			}
			nchars = 0;
			if (dest == 0) {
				// skipped conversion: the input is consumed but not added to chars_read
				for (;;) {
					int w = fmt.field_width;
					fmt.field_width = w - 1;
					if (w == 0) {
						break;
					}
					in = GET_CHAR();
					last = in;
					if ((signed char)in == -1) {
						break;
					}
					nchars++;
				}
				if (nchars == 0) {
					goto end;
				}
				conversions++;
				break;
			}
			for (;;) {
				int w = fmt.field_width;
				fmt.field_width = w - 1;
				if (w == 0) {
					break;
				}
				in = GET_CHAR();
				last = in;
				if ((signed char)in == -1) {
					break;
				}
				if (fmt.argument_options == wchar_argument) {
					unsigned char b = (unsigned char)in;
					fn_80078BC8(dest, &b, 1);
					dest = (char*)dest + 1;
				} else {
					*(unsigned char*)dest = (unsigned char)in;
					dest = (char*)dest + 1;
				}
				nchars++;
			}
			if (nchars == 0) {
				goto end;
			}
			chars_read += nchars;
			ret_val++;
			conversions++;
			break;
		}

		case 's':
		case '[': {
			if (fmt.conversion_char == 's') {
				in = GET_CHAR();
				while (_isspace((unsigned char)in)) {
					chars_read++;
					in = GET_CHAR();
				}
				UNGET_CHAR(in);
			}
			nchars = 0;
			if (dest == 0) {
				for (;;) {
					int w = fmt.field_width;
					fmt.field_width = w - 1;
					if (w == 0) {
						break;
					}
					in = GET_CHAR();
					last = in;
					if ((signed char)in == -1) {
						break;
					}
					if (!(fmt.char_set[(unsigned char)in >> 3] & (1 << (in & 7)))) {
						break;
					}
					nchars++;
				}
				if (nchars == 0) {
					UNGET_CHAR(last);
					break;
				}
				chars_read += nchars;
				if (fmt.field_width >= 0) {
					UNGET_CHAR(last);
				}
				conversions++;
				break;
			}
			for (;;) {
				int w = fmt.field_width;
				fmt.field_width = w - 1;
				if (w == 0) {
					break;
				}
				in = GET_CHAR();
				last = in;
				if ((signed char)in == -1) {
					break;
				}
				if (!(fmt.char_set[(unsigned char)in >> 3] & (1 << (in & 7)))) {
					break;
				}
				if (fmt.argument_options == wchar_argument) {
					unsigned char b = (unsigned char)in;
					fn_80078BC8(dest, &b, 1);
					dest = (char*)dest + 2;
				} else {
					*(unsigned char*)dest = (unsigned char)in;
					dest = (char*)dest + 1;
				}
				nchars++;
			}
			if (nchars == 0) {
				UNGET_CHAR(last);
				goto end;
			}
			chars_read += nchars;
			if (fmt.argument_options == wchar_argument) {
				*(unsigned short*)dest = 0;
			} else {
				*(unsigned char*)dest = 0;
			}
			ret_val++;
			if (fmt.field_width >= 0) {
				UNGET_CHAR(last);
			}
			conversions++;
			break;
		}

		case 'n': {
			if (dest != 0) {
				switch (fmt.argument_options) {
				case normal_argument:
				case long_argument:
					*(int*)dest = chars_read;
					break;
				case char_argument:
					*(unsigned char*)dest = (unsigned char)chars_read;
					break;
				case short_argument:
					*(unsigned short*)dest = (unsigned short)chars_read;
					break;
				case long_long_argument:
					*(long long*)dest = (long long)chars_read;
					break;
				default:
					break;
				}
			}
			break;
		}

		case 'e': case 'E': case 'f': case 'g': case 'G': case 'a': {
			double v = fn_8007CE30(fmt.field_width, ReadProc, ReadProcArg, &nchars, &ovf);
			if (nchars == 0) {
				goto end;
			}
			chars_read += nchars;
			if (dest != 0) {
				if (fmt.argument_options == normal_argument) {
					*(float*)dest = (float)v;
				} else if (fmt.argument_options == double_argument || fmt.argument_options == long_double_argument) {
					*(double*)dest = v;
				}
				ret_val++;
			}
			conversions++;
			break;
		}

		default: {
			// d i o u x X
			int base;
			switch (fmt.conversion_char) {
			case 'i': base = 0; break;
			case 'o': base = 8; break;
			case 'x': case 'X': base = 16; break;
			default: base = 10; break;
			}
			unsigned long long ll = 0;
			unsigned long ul = 0;
			if (fmt.argument_options == long_long_argument) {
				ll = fn_8007E158(base, fmt.field_width, ReadProc, ReadProcArg, &nchars, &neg, &ovf);
			} else {
				ul = __strtoul(base, fmt.field_width, ReadProc, ReadProcArg, &nchars, &neg, &ovf);
			}
			if (nchars == 0) {
				goto end;
			}
			chars_read += nchars;
			if (fmt.argument_options == long_long_argument) {
				if (neg) {
					ll = 0ULL - ll;
				}
			} else if (neg) {
				ul = 0UL - ul;
			}
			if (dest != 0) {
				switch (fmt.argument_options) {
				case normal_argument:
				case long_argument:
					*(unsigned long*)dest = ul;
					break;
				case char_argument:
					*(unsigned char*)dest = (unsigned char)ul;
					break;
				case short_argument:
					*(unsigned short*)dest = (unsigned short)ul;
					break;
				case long_long_argument:
					*(unsigned long long*)dest = ll;
					break;
				default:
					break;
				}
				ret_val++;
			}
			conversions++;
			break;
		}
		}
	}

end:
	if (ReadProc(ReadProcArg, 0, __TestForError) == 0 || conversions != 0) {
		return ret_val;
	}
	return -1;
}
