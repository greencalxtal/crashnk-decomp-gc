// buffer_prep.c: Metrowerks MSL/runtime unit transferred from
// doldecomp/mkdd libs/PowerPC_EABI_Support (CC0 1.0).
// retail .text 0x80077CB4-0x80077CE8 (__prep_buffer).

#ifndef _MSL_WIDE_CHAR
#define _MSL_WIDE_CHAR
#endif

#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_files.h"
#include "types.h"

void __prep_buffer(FILE *file)
{
	file->mBufferPtr = file->mBuffer;
	file->mBufferLength = file->mBufferSize;
	file->mBufferLength = file->mBufferLength - (file->mPosition & file->mBufferAlignment);
	file->mBufferPosition = file->mPosition;
	return;
}

