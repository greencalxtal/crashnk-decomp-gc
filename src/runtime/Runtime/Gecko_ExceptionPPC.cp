// Runtime/Gecko_ExceptionPPC.cp: Metrowerks MSL/runtime unit transferred from
// doldecomp/mkdd libs/PowerPC_EABI_Support (CC0 1.0).
// retail 0x80009484-0x800094EC (__unregister_fragment, __register_fragment),
// .bss 0x8022E6C0. fragmentinfo is not static here: retail fn_80009280, which
// is not part of this carve yet, also reads it.

#include "PowerPC_EABI_Support/Runtime/Gecko_ExceptionPPC.h"
#include "PowerPC_EABI_Support/Runtime/MWCPlusPlusLib.h"
#include "PowerPC_EABI_Support/Runtime/NMWException.h"
#include "PowerPC_EABI_Support/Runtime/__ppc_eabi_linker.h"

typedef struct ProcessInfo
{
    __eti_init_info* exception_info;
    char* TOC;
    int active;
} ProcessInfo;

#define MAXFRAGMENTS 1
ProcessInfo fragmentinfo[MAXFRAGMENTS];

typedef void (*DeleteFunc)(void*);

int __register_fragment(struct __eti_init_info* info, char* TOC)
{
    ProcessInfo* f = fragmentinfo;
    int i;

    for (i = 0; i < MAXFRAGMENTS; i++, f++)
    {
        if (f->active == 0)
        {
            f->exception_info = info;
            f->TOC = TOC;
            f->active = 1;
            return i;
        }
    }

    return -1;
}

void __unregister_fragment(int fragmentID)
{
    ProcessInfo* f;

    if (fragmentID >= 0 && fragmentID < MAXFRAGMENTS)
    {
        f = &fragmentinfo[fragmentID];
        f->exception_info = 0;
        f->TOC = 0;
        f->active = 0;
    }
}
