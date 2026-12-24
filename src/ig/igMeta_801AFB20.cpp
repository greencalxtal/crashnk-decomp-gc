// Engine unit .text 0x801AFB20..0x801AFB4C: forwarder around one call
// (retail fn_801AFB20, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" int fn_801AEBCC(char* p, int n);

// Returns the callee result (r3); the caller tests it against 1.
extern "C" int fn_801AFB20(char* a0) {
    return fn_801AEBCC(*(char**)(a0 + 0x58), *(int*)(a0 + 0x5C));
}
