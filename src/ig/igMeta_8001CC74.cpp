// Engine unit .text 0x8001CC74..0x8001CC80: stores a global pointer
// (1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void* lbl_802329E0;

extern "C" void fn_8001CC74(void* value) {
    lbl_802329E0 = value;
}
