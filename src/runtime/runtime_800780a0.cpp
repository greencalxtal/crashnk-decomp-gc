// runtime unit .text 0x800780A0-0x8007846C

// MSL __fread (fn_800780A0) and fread (fn_800783F0), listed in reverse retail
// order for -inline auto,deferred.
extern "C" {
#define _MSL_WIDE_CHAR
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_files.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/wchar_io.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/critical_regions.h"
#include "string.h"

int __flush_line_buffered_output_files(void);
int fn_80077BE4(FILE* file, size_t* bytes_loaded, int alignment);
size_t fn_800780A0(void* ptr, size_t memb_size, size_t memb_count, FILE* file);

size_t fn_800783F0(void* ptr, size_t memb_size, size_t memb_count, FILE* file)
{
	size_t retval;

	__begin_critical_region(stdin_access);
	retval = fn_800780A0(ptr, memb_size, memb_count, file);
	__end_critical_region(stdin_access);

	return retval;
}

size_t fn_800780A0(void* ptr, size_t memb_size, size_t memb_count, FILE* file)
{
	unsigned char* read_ptr;
	size_t bytes_read;
	size_t bytes_to_go;
	size_t num_bytes;
	int always_buffer;
	int result;

	if (fwide(file, 0) == 0) {
		fwide(file, -1);
	}

	bytes_to_go = memb_size * memb_count;

	if (bytes_to_go == 0 || file->mState.error || file->mMode.file_kind == __closed_file) {
		return 0;
	}

	always_buffer = 1;
	if (file->mMode.binary_io && file->mMode.buffer_mode != 2) {
		always_buffer = 0;
	}

	if (file->mState.io_state == __neutral && file->mMode.io_mode & 1) {
		file->mState.io_state = __reading;
		file->mBufferLength   = 0;
	}

	if (file->mState.io_state < __reading) {
		file->mState.error  = 1;
		file->mBufferLength = 0;
		return 0;
	}

	if (file->mMode.buffer_mode & 1) {
		if (__flush_line_buffered_output_files()) {
			file->mState.error  = 1;
			file->mBufferLength = 0;
			return 0;
		}
	}

	read_ptr   = (unsigned char*)ptr;
	bytes_read = 0;

	if (bytes_to_go && file->mState.io_state >= __rereading) {
		do {
			if (fwide(file, 0) == 1) {
				*(wchar_t*)read_ptr = file->mUngetcWideBuffer[file->mState.io_state - __rereading];
				read_ptr += sizeof(wchar_t);
				bytes_read += sizeof(wchar_t);
				bytes_to_go -= sizeof(wchar_t);
			} else {
				*read_ptr = file->mUngetcBuffer[file->mState.io_state - __rereading];
				read_ptr++;
				bytes_read++;
				bytes_to_go--;
			}
			file->mState.io_state--;
		} while (bytes_to_go && file->mState.io_state >= __rereading);

		if (file->mState.io_state == __reading) {
			file->mBufferLength = file->mBufferLength2;
		}
	}

	if (bytes_to_go && (file->mBufferLength || always_buffer)) {
		do {
			if (file->mBufferLength == 0) {
				result = fn_80077BE4(file, 0, 0);

				if (result) {
					if (result == 1) {
						file->mState.error  = 1;
						file->mBufferLength = 0;
					} else {
						file->mState.io_state = __neutral;
						file->mState.eof      = 1;
						file->mBufferLength   = 0;
					}
					bytes_to_go = 0;
					break;
				}
			}

			num_bytes = file->mBufferLength;
			if (num_bytes > bytes_to_go) {
				num_bytes = bytes_to_go;
			}

			memcpy(read_ptr, file->mBufferPtr, num_bytes);
			read_ptr += num_bytes;
			bytes_read += num_bytes;
			bytes_to_go -= num_bytes;
			file->mBufferPtr += num_bytes;
			file->mBufferLength -= num_bytes;
		} while (bytes_to_go && always_buffer);
	}

	if (bytes_to_go && !always_buffer) {
		char* save_buffer = file->mBuffer;
		size_t save_size  = file->mBufferSize;

		file->mBuffer     = (char*)read_ptr;
		file->mBufferSize = bytes_to_go;

		result = fn_80077BE4(file, &num_bytes, 1);

		if (result) {
			if (result == 1) {
				file->mState.error  = 1;
				file->mBufferLength = 0;
			} else {
				file->mState.io_state = __neutral;
				file->mState.eof      = 1;
				file->mBufferLength   = 0;
			}
		}

		bytes_read += num_bytes;

		file->mBuffer     = save_buffer;
		file->mBufferSize = save_size;
		__prep_buffer(file);
		file->mBufferLength = 0;
	}

	return bytes_read / memb_size;
}
}
