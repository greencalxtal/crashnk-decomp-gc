// Engine unit .text 0x80022F30..0x80022F80: lazy buffer accessor
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_80022CA0(void* self);

extern "C" void* fn_80022F30(void* self) {
    if (*(void**)((char*)self + 8) == 0)
        fn_80022CA0(self);
    if (*(int*)((char*)self + 0xC) < 1)
        return 0;
    return *(void**)((char*)self + 8);
}
