// scanf.c: Metrowerks MSL C library unit transferred from doldecomp/mkdd
// libs/PowerPC_EABI_Support (CC0 1.0).
// retail .text 0x8007B5F8-0x8007B74C (sscanf, __StringRead); __sformatter drifted and stays extern.
// Listed in reverse retail address order: -inline auto,deferred emits last-to-first.

#include "math.h"
#include "stdarg.h"
#include "ctype.h"
#include "stdio.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/stdio_api.h"

typedef long long intmax_t;

#define PTRDIFF __typeof__((char*)0 - (char*)0)
typedef PTRDIFF ptrdiff_t;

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

#define set_char_map(map, ch) map[(unsigned char)ch >> 3] |= (1 << (ch & 7))
#define tst_char_map(map, ch) (map[(unsigned char)ch >> 3] & (1 << (ch & 7)))

extern int __sformatter(int (*ReadProc)(void*, int, int), void* ReadProcArg, const char* format_str, va_list arg);

static __inline int vsscanf(const char* s, const char* format, va_list arg)
{
	__InStrCtrl isc;
	isc.NextChar = (char*)s;

	if ((s == 0) || (*isc.NextChar == '\0')) {
		return -1;
	}

	isc.NullCharDetected = 0;
	return __sformatter(&__StringRead, (void*)&isc, format, arg);
}

int __StringRead(void* pPtr, int ch, int act)
{
	char ret;
	__InStrCtrl* Iscp = (__InStrCtrl*)pPtr;

	switch (act) {
	case __GetAChar:
		ret = *(Iscp->NextChar);

		if (ret == '\0') {
			Iscp->NullCharDetected = 1;
			return -1;
		} else {
			Iscp->NextChar++;
			return (unsigned char)ret;
		}

	case __UngetAChar:
		if (Iscp->NullCharDetected == 0) {
			Iscp->NextChar--;
		} else {
			Iscp->NullCharDetected = 0;
		}

		return ch;

	case __TestForError:
		return Iscp->NullCharDetected;
	}

	return 0;
}

int sscanf(const char* s, const char* pFormat, ...)
{
	va_list args;
	va_start(args, pFormat);
	return vsscanf(s, pFormat, args);
}
