// runtime unit .text 0x80077BE4-0x80077CB4

// MSL __load_buffer.
extern "C" {
#define _MSL_WIDE_CHAR
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_files.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/wchar_io.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/critical_regions.h"

int fn_80077BE4(FILE* file, size_t* bytes_loaded, int alignment)
{
	int result;

	file->mBufferPtr    = file->mBuffer;
	file->mBufferLength = file->mBufferSize;
	file->mBufferLength = file->mBufferLength - (file->mPosition & file->mBufferAlignment);
	file->mBufferPosition = file->mPosition;

	if (alignment == 1) {
		file->mBufferLength = file->mBufferSize;
	}

	result = file->readFunc(file->mHandle, file->mBuffer, (size_t*)&file->mBufferLength, file->ref_con);

	if (result == 2) {
		file->mBufferLength = 0;
	}

	if (bytes_loaded) {
		*bytes_loaded = file->mBufferLength;
	}

	if (result) {
		return result;
	}

	file->mPosition += file->mBufferLength;
	return 0;
}
}
