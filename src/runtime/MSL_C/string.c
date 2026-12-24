// string.c: Metrowerks MSL/runtime unit transferred from
// doldecomp/mkdd libs/PowerPC_EABI_Support (CC0 1.0).
// retail .text 0x8007C8A4-0x8007CCE8 + the strpbrk bitset template (.rodata 0x801E67B8, 0x20). strpbrk/strncat reconstructed from the retail bytes (mkdd stubs them); strtok is fn_8007C768; its two static pointers start at the "" that heads the string pool at 0x801E67F8, owned by another unit.

// -inline auto,deferred emits functions in REVERSE definition order: the
// source lists them last-to-first (strlen ... strpbrk).

#include "types.h"
//#define K1 0x80808080
//#define K2 0xFEFEFEFF

typedef struct { unsigned char b[32]; } charset_t;

size_t(strlen)(const char* str)
{
	size_t len = -1;
	u8* p      = (u8*)str - 1;

	do
		len++;
	while (*++p);
	return (len);
}

char*(strcpy)(char* dst, const char* src)
{
	register u8 *destb, *fromb;
	register u32 w, t, align;

	u32 K1, K2;

	fromb = (u8*)src;
	destb = (u8*)dst;

	if ((align = ((int)fromb & 3)) != ((int)destb & 3)) {
		goto bytecopy;
	}

	if (align) {
		if ((*destb = *fromb) == 0)
			return (dst);
		for (align = 3 - align; align; align--) {
			if ((*(++destb) = *(++fromb)) == 0)
				return (dst);
		}
		++destb;
		++fromb;
	}

	w = *((int*)(fromb));

	K2 = 0xFEFEFEFF;
	t = w + K2;

	K1 = 0x80808080;

	t &= K1;
	if (t)
		goto bytecopy;
	--((int*)(destb));

	do {
		*(++((int*)(destb))) = w;
		w                    = *(++((int*)(fromb)));

		t = w + K2;
		t &= K1;
		if (t)
			goto adjust;
	} while (1);

adjust:
	++((int*)(destb));
bytecopy:
	if ((*destb = *fromb) == 0)
		return dst;
	do {
		if ((*(++destb) = *(++fromb)) == 0)
			return dst;
	} while (1);

	return dst;
}

char* strncpy(char* dst, const char* src, size_t n)
{
	const unsigned char* p = (const unsigned char*)src - 1;
	unsigned char* q       = (unsigned char*)dst - 1;
	unsigned char zero     = 0;

	n++;

	while (--n)
		if (!(*++q = *++p)) {
			while (--n)
				*++q = 0;
			break;
		}
	return (dst);
}

char* strcat(char* dst, const char* src)
{
	const u8* p = (u8*)src - 1;
	u8* q       = (u8*)dst - 1;

	while (*++q)
		;

	q--;

	while (*++q = *++p)
		;

	return (dst);
}

char *strncat(char *dst, const char *src, size_t n)
{
    const char *s = src - 1;
    char *p = dst - 1;
    unsigned char c;
    while ((c = *++p) != 0)
        ;
    --p;
    ++n;
    while (--n) {
        c = *++s;
        *++p = c;
        if (c == 0) {
            --p;
            break;
        }
    }
    *++p = 0;
    return dst;
}

int strcmp(const char* str1, const char* str2)
{
	// bless metrowerks for this implementation

	register u8* left  = (u8*)str1;
	register u8* right = (u8*)str2;
	u32 align, l1, r1, x;

	u32 K1, K2;

	l1 = *left;
	r1 = *right;
	if (l1 - r1) {
		return (l1 - r1);
	}

	if ((align = ((int)left & 3)) != ((int)right & 3)) {
		goto bytecopy;
	}
	if (align) {
		if (l1 == 0) {
			return 0;
		}
		for (align = 3 - align; align; align--) {
			l1 = *(++left);
			r1 = *(++right);
			if (l1 - r1) {
				return (l1 - r1);
			}
			if (l1 == 0) {
				return 0;
			}
		}
		left++;
		right++;
	}

	l1 = *(int*)left;
	r1 = *(int*)right;

	K1 = 0x80808080;
	K2 = 0xFEFEFEFF;

	x  = l1 + K2;
	if (x & K1) {
		goto adjust;
	}
	while (l1 == r1) {
		l1 = *(++((int*)(left)));
		r1 = *(++((int*)(right)));
		x  = l1 + K2;
		if (x & K1) {
			goto adjust;
		}
	}
	if (l1 > r1)
		return 1;
	return -1;

adjust:
	l1 = *left;
	r1 = *right;
	if (l1 - r1) {
		return (l1 - r1);
	}
bytecopy:
	if (l1 == 0) {
		return 0;
	}
	do {
		l1 = *(++left);
		r1 = *(++right);
		if (l1 - r1) {
			return (l1 - r1);
		}
		if (l1 == 0) {
			return 0;
		}
	} while (1);
}

int strncmp(const char* str1, const char* str2, size_t n)
{
	const u8* p1 = (u8*)str1 - 1;
	const u8* p2 = (u8*)str2 - 1;
	u32 c1, c2;

	n++;

	while (--n)
		if ((c1 = *++p1) != (c2 = *++p2))
			return (c1 - c2);
		else if (!c1)
			break;
	return 0;
}

char* strchr(const char* str, int chr)
{
	const u8* p = (u8*)str - 1;
	u32 c       = (chr & 0xFF);
	u32 ch;

	while (ch = *++p)
		if (ch == c)
			return ((char*)p);

	return (c ? 0 : (char*)p);
}

char* strrchr(const char* str, int chr)
{
	const u8* p = (u8*)str - 1;
	const u8* q = 0;
	u32 c       = (chr & 0xFF);
	u32 ch;

	while (ch = *++p)
		if (ch == c)
			q = p;

	if (q)
		return ((char*)q);

	return (c ? 0 : (char*)p);
}

char *strpbrk(const char *s1, const char *s2)
{
    charset_t tbl = {{0}};
    const unsigned char *p = (const unsigned char *)s2 - 1;
    int mask = 1;
    int c;

    while ((c = *++p) != 0) {
        tbl.b[(c >> 3) & 31] |= mask << (c & 7);
    }

    p = (const unsigned char *)s1 - 1;
    while ((c = *++p) != 0) {
        if (tbl.b[(c >> 3) & 31] & (mask << (c & 7)))
            return (char *)p;
    }
    return 0;
}

extern const unsigned char lbl_801E67F8[];

char* fn_8007C768(char* str, const char* control)
{
	static unsigned char* s = (unsigned char*)lbl_801E67F8;
	static unsigned char* n = (unsigned char*)lbl_801E67F8;
	charset_t set = {{0}};
	unsigned char* p;
	int c;

	if (str) {
		n = (unsigned char*)str;
	}

	p = (unsigned char*)control - 1;
	while ((c = *++p) != 0) {
		set.b[(c >> 3) & 31] |= 1 << (c & 7);
	}

	p = n - 1;
	while ((c = *++p) != 0) {
		if (!(set.b[(c >> 3) & 31] & (1 << (c & 7)))) {
			break;
		}
	}

	if (!c) {
		n = s;
		return 0;
	}

	str = (char*)p;
	while ((c = *++p) != 0) {
		if (set.b[(c >> 3) & 31] & (1 << (c & 7))) {
			break;
		}
	}

	if (!c) {
		n = s;
	} else {
		n  = p + 1;
		*p = 0;
	}

	return str;
}
