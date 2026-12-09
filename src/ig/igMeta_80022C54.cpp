// Engine unit .text 0x80022C54..0x80022C84: constant accessor, a forwarder and
// an empty function (3 functions). Flags: cflags_engine in configure.py (GC/2.7).

// Out-of-line call: the empty helper must not be inlined into the forwarder.
#pragma auto_inline off

extern "C" void fn_80022C80(void*);

extern "C" int fn_80022C54() {
    return 1;
}

extern "C" void fn_80022C5C(void* self) {
    fn_80022C80(*(void**)((char*)self + 0x34));
}

extern "C" void fn_80022C80(void*) {}
