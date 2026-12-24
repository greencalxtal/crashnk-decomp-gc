// Runtime/__init_cpp_exceptions.cpp: Metrowerks MSL/runtime unit transferred from
// doldecomp/mkdd libs/PowerPC_EABI_Support (CC0 1.0).
// retail 0x80007E30-0x80007EAC (GetR2, __fini_cpp_exceptions, __init_cpp_exceptions),
// plus .ctors 0x801E6120 and .dtors 0x801E6180-0x801E6188. Functions are listed
// last-to-first (-inline auto,deferred reverses them). GetR2 is `asm` as in the
// library: a register move with no C form.

#include "types.h"
#include "PowerPC_EABI_Support/Runtime/NMWException.h"
#include "PowerPC_EABI_Support/Runtime/__ppc_eabi_linker.h"
#include "PowerPC_EABI_Support/Runtime/__init_cpp_exceptions.h"

static int fragmentID = -2;

extern char* GetR2();

void __init_cpp_exceptions()
{
	if ((s32)fragmentID == -2) {
		char* R2   = GetR2();
        fragmentID = __register_fragment(_eti_init_info, R2);
	}
}

void __fini_cpp_exceptions()
{
	if ((s32)fragmentID != -2) {
		__unregister_fragment(fragmentID);
		fragmentID = -2;
	}
}

// clang-format off
asm char* GetR2()
{
	nofralloc
	mr r3, r2
	blr
}
// clang-format on

__declspec(section ".ctors") extern void* const __init_cpp_exceptions_reference  = __init_cpp_exceptions;
#pragma force_active on
__declspec(section ".dtors") void* __destroy_global_chain_reference = __destroy_global_chain;
__declspec(section ".dtors") void* const __fini_cpp_exceptions_reference  = __fini_cpp_exceptions;
#pragma force_active off
