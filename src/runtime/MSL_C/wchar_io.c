// wchar_io.c: Metrowerks MSL C library unit transferred from doldecomp/mkdd
// libs/PowerPC_EABI_Support (CC0 1.0).
// retail .text 0x8007E9A0-0x8007EA28 (fwide); the other wide-char functions are absent.

#include "types.h"

#ifndef _MSL_WIDE_CHAR
#define _MSL_WIDE_CHAR
#endif

#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_files.h"

int fwide(FILE* stream, int mode)
{
	int res;
	int orientation;

	if (stream == nullptr || stream->mMode.file_kind == __closed_file)
		return 0;

	orientation = stream->mMode.file_orientation;
	switch (orientation) {
	case __unoriented:
		if (mode > 0)
			stream->mMode.file_orientation = __wide_oriented;
		else if (mode < 0)
			stream->mMode.file_orientation = __char_oriented;

		res = mode;
		break;

	case __wide_oriented:
		res = 1;
		break;

	case __char_oriented:
		res = -1;
		break;
	}
	return res;
}
