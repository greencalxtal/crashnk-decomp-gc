// file_io.c: Metrowerks MSL C library unit transferred from doldecomp/mkdd
// libs/PowerPC_EABI_Support (CC0 1.0).
// retail 0x8007846C (fflush); retail fclose is bigger than mkdd's (0x1BC vs 0xC0, version drift).

#include "types.h"
#include "string.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_files.h"

int fclose_8007846C(FILE* file)
{
	u32 pos;

	if (file == nullptr) {
		return __flush_all();
	}

	if (file->mState.error != 0 || file->mMode.file_kind == __closed_file) {
		return -1;
	}

	if (file->mMode.io_mode == 1) {
		return 0;
	}

	if (file->mState.io_state >= 3) {
		file->mState.io_state = 2;
	}

	if (file->mState.io_state == 2) {
		file->mBufferLength = 0;
	}

	if (file->mState.io_state != 1) {
		file->mState.io_state = 0;
		return 0;
	}

	if (file->mMode.file_kind != __disk_file || (pos = ftell(file)) < 0)
		pos = 0;

	if (__flush_buffer(file, 0) != 0) {
		file->mState.error  = 1;
		file->mBufferLength = 0;
		return -1;
	}

	file->mState.io_state = 0;
	file->mPosition       = pos;
	file->mBufferLength   = 0;
	return 0;
}
