// runtime unit .text 0x800795F4-0x800796DC

// MSL printf.
extern "C" {
#define _MSL_WIDE_CHAR
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_files.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/wchar_io.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/critical_regions.h"
#include "stdarg.h"
#include "stdio.h"

extern void* __FileWrite(void* pFile, const char* pBuffer, size_t char_num);
int __pformatter(void* (*WriteProc)(void*, const char*, size_t), void* arg, const char* fmt, va_list a);

int fn_800795F4(const char* format, ...)
{
	int ret;
	va_list args;

	if (fwide(stdout, -1) >= 0) {
		return -1;
	}

	__begin_critical_region(stdin_access);
	va_start(args, format);
	ret = __pformatter(&__FileWrite, (void*)stdout, format, args);
	va_end(args);
	__end_critical_region(stdin_access);
	return ret;
}
}
