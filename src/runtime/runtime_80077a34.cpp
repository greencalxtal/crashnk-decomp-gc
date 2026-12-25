// runtime unit .text 0x80077A34-0x80077B20

// MSL bsearch.
#include "types.h"

extern "C" void* fn_80077A34(const void* key, const void* base, u32 nmemb, u32 size,
                             int (*compare)(const void*, const void*))
{
	u32 l, r, m;
	int c;
	const char* mp;

	if (!key || !base || !nmemb || !size || !compare) {
		return 0;
	}

	mp = (const char*)base;
	c  = compare(key, mp);
	if (c == 0) {
		return (void*)mp;
	} else if (c < 0) {
		return 0;
	}

	l = 1;
	r = nmemb - 1;
	while (l <= r) {
		m  = (l + r) / 2;
		mp = (const char*)base + size * m;
		c  = compare(key, mp);
		if (c == 0) {
			return (void*)mp;
		} else if (c < 0) {
			r = m - 1;
		} else {
			l = m + 1;
		}
	}

	return 0;
}
