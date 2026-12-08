// arith.c: Metrowerks MSL C library unit transferred from doldecomp/mkdd
// libs/PowerPC_EABI_Support (CC0 1.0).
// retail .text 0x800779CC-0x80077A34 (div, abs).
// Listed in reverse retail address order: -inline auto,deferred emits last-to-first.

#include "PowerPC_EABI_Support/MSL_C/MSL_Common/arith.h"

int abs(int x)
{
	if (x < 0)
		return -x;
	else
		return x;
}

div_t div(s32 __numer, s32 __denom)
{
	int iVar1;
	int iVar2;
	int iVar3;
	div_t ret;

	iVar2 = 1;
	iVar3 = 1;
	if (__numer < 0) {
		__numer = -__numer;
		iVar2   = -1;
	}
	if (__denom < 0) {
		__denom = -__denom;
		iVar3   = -1;
	}
	iVar1 = (__numer / __denom) * (iVar2 * iVar3);

	ret.quot = iVar1;
	ret.rem  = __numer * iVar2 - iVar3 * (iVar1 * __denom);
	return ret;
}
