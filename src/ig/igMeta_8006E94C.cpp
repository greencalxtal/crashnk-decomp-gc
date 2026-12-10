// Engine unit .text 0x8006E94C..0x8006E95C: installs a vtable pointer
// (fn_8006E94C). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" char lbl_801FCE90[];

extern "C" void fn_8006E94C(void* self) {
    *(void**)self = lbl_801FCE90;
}
