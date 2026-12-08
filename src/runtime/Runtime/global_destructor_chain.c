// Runtime/global_destructor_chain.c: Metrowerks MSL/runtime unit transferred from
// doldecomp/mkdd libs/PowerPC_EABI_Support (CC0 1.0).
// retail 0x80006AE0-0x80006B40 (__destroy_global_chain,
// __register_global_object), .sbss 0x80297538, .dtors 0x801E6188 (its own
// __destroy_global_chain_reference, the third .dtors word). __register_atexit is absent from
// the retail image. Build with the MSL_C flags (-inline auto,deferred).

#include "PowerPC_EABI_Support/Runtime/global_destructor_chain.h"
#include "PowerPC_EABI_Support/Runtime/MWCPlusPlusLib.h"

DestructorChain *__global_destructor_chain;

void *__register_global_object(void *object, void *destructor, void *regmem)
{
	((DestructorChain *)regmem)->next = __global_destructor_chain;
	((DestructorChain *)regmem)->destructor = destructor;
	((DestructorChain *)regmem)->object = object;
	__global_destructor_chain = (DestructorChain *)regmem;

	return object;
}

void __destroy_global_chain(void)
{
	DestructorChain *iter;

	while ((iter = __global_destructor_chain) != 0)
	{
		__global_destructor_chain = iter->next;
		DTORCALL_COMPLETE(iter->destructor, iter->object);
	}
}

__declspec(section ".dtors") static void *const __destroy_global_chain_reference = __destroy_global_chain;
