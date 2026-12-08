// abort_exit.c: Metrowerks MSL/runtime unit transferred from
// doldecomp/mkdd libs/PowerPC_EABI_Support (CC0 1.0).
// PARTIAL: exit (0x800740C0) and abort (0x800741B0) are byte-identical with the mkdd_runtime flag variant, but the standalone __exit (fn_8007424C) drifted; the unit is not adoptable until __exit is re-sourced.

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

void abort(void)
{
	raise(1);
	__aborting = 1;
	exit(1);
}

void atexit(void)
{
	// UNUSED FUNCTION
}

void __atexit(void)
{
	// UNUSED FUNCTION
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
	__exit(status);
}

void __exit(int status)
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
