// Engine unit .text 0x80020E48..0x80020E64: stores a handler in the vtable-like
// slot of a global object (1 function). Flags: cflags_engine in configure.py
// (GC/2.7).

extern "C" void* lbl_80232A28;
extern "C" void fn_80020E64();

extern "C" void fn_80020E48() {
    *(void**)((char*)lbl_80232A28 + 0x3C) = (void*)fn_80020E64;
}
