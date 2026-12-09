// Engine unit .text 0x801246DC..0x80124780: instance creation of a class
// with a vtable chain and immediate delete (retail fn_801246DC, 1 function).
// The chain of the IG_CREATE macros in include/ig/ig_twins.h.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char __vt__10igDataList[];
extern "C" char __vt__16igTList_801F1880[];
extern "C" char __vt__12igObjectList[];
extern "C" char lbl_80213C98[];
extern "C" char lbl_8021AC54[];
extern "C" char lbl_8021ABFC[];

IG_CREATE6(fn_801246DC, 0x20, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_80213C98, lbl_8021AC54, lbl_8021ABFC)
