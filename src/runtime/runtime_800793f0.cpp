// runtime unit .text 0x800793F0-0x8007947C

// MSL vfprintf.
extern "C" {
#define _MSL_WIDE_CHAR
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_files.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/wchar_io.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/critical_regions.h"
#include "stdarg.h"
#include "stdio.h"

extern void* __FileWrite(void* pFile, const char* pBuffer, size_t char_num);
int __pformatter(void* (*WriteProc)(void*, const char*, size_t), void* arg, const char* fmt, va_list a);

int fn_800793F0(FILE* file, const char* format, va_list arg)
{
	int ret;

	if (fwide(file, -1) >= 0) {
		return -1;
	}

	__begin_critical_region(stdin_access);
	ret = __pformatter(&__FileWrite, file, format, arg);
	__end_critical_region(stdin_access);
	return ret;
}
}
