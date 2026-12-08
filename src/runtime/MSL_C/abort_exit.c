// abort_exit.c: Metrowerks MSL/runtime unit transferred from
// doldecomp/mkdd libs/PowerPC_EABI_Support (CC0 1.0).
// retail 0x800740C0-0x8007424C (exit, abort). Functions are listed
// last-to-first: -inline auto,deferred emits them in reverse order. The
// retail image has no standalone __exit/atexit/__atexit (__exit is inlined into
// exit), so __exit is a static helper here and the empty stubs are omitted.
// fn_8007424C is not __exit: it belongs to ansi_files.c.

#include "PowerPC_EABI_Support/MSL_C/MSL_Common/critical_regions.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/signal.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/abort_exit.h"

void __destroy_global_chain(void);
void _ExitProcess(void);

extern void (*_dtors[])(void);

static void (*__console_exit)(void);
void (*__stdio_exit)(void);
static int __atexit_curr_func;
int __aborting;

static void (*__atexit_funcs[64])(void);

static inline void __exit_inline(int status)
{
	__begin_critical_region(atexit_funcs_access);
	while (__atexit_curr_func > 0)
		__atexit_funcs[--__atexit_curr_func]();
	__end_critical_region(atexit_funcs_access);
	__kill_critical_regions();
	if (__console_exit != NULL)
	{
		__console_exit();
		__console_exit = NULL;
	}
	_ExitProcess();
}

void abort(void)
{
	raise(1);
	__aborting = 1;
	exit(1);
}

void exit(int status)
{
	int i;
	void (**dtor)(void);

	if (!__aborting) {
		__begin_critical_region(atexit_funcs_access);
		__end_critical_region(atexit_funcs_access);
		__destroy_global_chain();
		dtor = _dtors;
		while (*dtor != NULL) {
			(*dtor)();
			dtor++;
		}
		if (__stdio_exit != NULL) {
			__stdio_exit();
			__stdio_exit = NULL;
		}
	}
	__exit_inline(status);
}
