// strtoul.c: Metrowerks MSL C library unit transferred from doldecomp/mkdd
// libs/PowerPC_EABI_Support (CC0 1.0).
// retail .text 0x8007DFBC-0x8007E158 (strtol, strtoul); __strtoul/__strtoull drifted from mkdd and stay extern.
// Listed in reverse retail address order: -inline auto,deferred emits last-to-first.

#include "PowerPC_EABI_Support/MSL_C/MSL_Common/strtoul.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/stdio_api.h"
#include "ctype.h"
#include "errno.h"
#include "limits.h"

enum scan_states {
	start          = 0x01,
	check_for_zero = 0x02,
	leading_zero   = 0x04,
	need_digit     = 0x08,
	digit_loop     = 0x10,
	finished       = 0x20,
	failure        = 0x40
};

#define final_state(scan_state) (scan_state & (finished | failure))
#define success(scan_state)     (scan_state & (leading_zero | digit_loop | finished))
#define fetch()                 (count++, (*ReadProc)(ReadProcArg, 0, __GetAChar))
#define unfetch(c)              (*ReadProc)(ReadProcArg, c, __UngetAChar)

unsigned long strtoul(const char* str, char** end, int base)
{
	unsigned long value;
	int count, negative, overflow;

	__InStrCtrl isc;
	isc.NextChar         = (char*)str;
	isc.NullCharDetected = 0;

	value = __strtoul(base, 0x7FFFFFFF, &__StringRead, (void*)&isc, &count, &negative, &overflow);

	if (end) {
		*end = (char*)str + count;
	}

	if (overflow) {
		value = ULONG_MAX;
		errno = 0x22;
	} else if (negative) {
		value = -value;
	}

	return value;
}

long strtol(const char* str, char** end, int base)
{
	unsigned long uvalue;
	long svalue;
	int count, negative, overflow;

	__InStrCtrl isc;
	isc.NextChar         = (char*)str;
	isc.NullCharDetected = 0;

	uvalue = __strtoul(base, 0x7FFFFFFF, &__StringRead, (void*)&isc, &count, &negative, &overflow);

	if (end) {
		*end = (char*)str + count;
	}

	if (overflow || (!negative && uvalue > LONG_MAX) || (negative && uvalue > -LONG_MIN)) {
		svalue = (negative ? -LONG_MIN : LONG_MAX);
		errno  = ERANGE;
	} else {
		svalue = (negative ? (long)-uvalue : (long)uvalue);
	}

	return svalue;
}
