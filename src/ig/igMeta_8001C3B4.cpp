// Engine unit .text 0x8001C3B4..0x8001C3FC: empty function and two lazy field
// accessors (3 functions). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" void fn_8001C3B4() {}

extern "C" void* fn_8001C3B8(void* self) {
    void* value = *(void**)((char*)self + 0x14);
    if (value != 0)
        return value;
    return *(void**)(*(char**)((char*)self + 0x8) + 0x80C);
}

extern "C" void* fn_8001C3D8(void* self) {
    void* value = *(void**)((char*)self + 0x14);
    if (value != 0)
        return (char*)value + *(int*)((char*)self + 0x54);
    return *(void**)(*(char**)((char*)self + 0x8) + 0x810);
}
