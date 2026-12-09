// Engine unit .text 0x8005FB6C..0x8005FB9C: stores an engine global in a slot.
#include "ig/ig_types.h"

extern "C" void* lbl_802339DC;

extern "C" void fn_8005FB6C(void* self) { *(void**)self = lbl_802339DC; }
extern "C" void fn_8005FB7C(void* self) { *(void**)self = lbl_802339DC; }
extern "C" void fn_8005FB8C(void* self) { *(void**)self = lbl_802339DC; }
