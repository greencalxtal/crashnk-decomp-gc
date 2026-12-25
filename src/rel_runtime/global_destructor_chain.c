// REL copy of MSL Runtime/global_destructor_chain.c (src/runtime/Runtime/):
// 0x135BCC-0x135C24, .dtors 0x4. __register_global_object and the chain head
// live in auto/tu_135698.cpp here.

#include "PowerPC_EABI_Support/Runtime/global_destructor_chain.h"
#include "PowerPC_EABI_Support/Runtime/MWCPlusPlusLib.h"

extern DestructorChain *__global_destructor_chain;

void __destroy_global_chain(void)
{
	DestructorChain *iter;

	while ((iter = __global_destructor_chain) != 0)
	{
		__global_destructor_chain = iter->next;
		DTORCALL_COMPLETE(iter->destructor, iter->object);
	}
}

// Global, under its own name, so the REL link can keep it (force_active in
// config.yml); .dtors 0x0 already holds __destroy_global_chain_reference.
__declspec(section ".dtors") void *const __destroy_global_chain_reference_2 = __destroy_global_chain;
