// runtime unit .text 0x80078BC8-0x80078CE8

// MSL mbtowc (UTF-8); same body as utf8_to_unicode in MSL_C/mbstring_utf8.c.
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/mbstring.h"

static inline int utf8_to_unicode(wchar_t* pwc, const char* s, size_t n)
{
	int number_of_bytes;
	int isUTF8;
	char* source;
	u16 result_chr = 0;

	if (!s) {
		return 0;
	}

	if (n <= 0) {
		return -1;
	}

	number_of_bytes = is_utf8_complete(s, n);
	if (number_of_bytes < 0) {
		return -1;
	}

	source = (char*)s;
	switch (number_of_bytes) {
	case 3:
		result_chr |= (*source++ & 0x0f);
		result_chr <<= 6;
	case 2:
		result_chr |= (*source++ & 0x3f);
		result_chr <<= 6;
	case 1:
		result_chr |= (*source++ & 0x7f);
	}

	if (result_chr == 0) {
		isUTF8 = 0;
	} else if (result_chr < 0x00000080) {
		isUTF8 = 1;
	} else if (result_chr < 0x00000800) {
		isUTF8 = 2;
	} else {
		isUTF8 = 3;
	}

	if (isUTF8 != number_of_bytes) {
		return -1;
	}
	if (pwc) {
		*pwc = result_chr;
	}

	return number_of_bytes;
}

extern "C" int fn_80078BC8(wchar_t* pwc, const char* s, size_t n)
{
	return utf8_to_unicode(pwc, s, n);
}
