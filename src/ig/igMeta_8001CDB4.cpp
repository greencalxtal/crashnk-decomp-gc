// Engine unit .text 0x8001CDB4..0x8001CE00: creates a helper object and hands
// it an argument (1 function). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void* fn_800575B0(void* arg);
extern "C" void fn_800564E0(void* object, void* arg);

extern "C" void fn_8001CDB4(void* self, void* arg) {
    *(void**)self = fn_800575B0(0);
    fn_800564E0(*(void**)self, arg);
}
