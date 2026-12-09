// Engine unit .text 0x8001E9D8..0x8001EA50: stores a name string (1 function).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" char* strncpy(char* dst, const char* src, unsigned long n);
extern "C" void* lbl_801F4A88;

extern "C" void fn_8001E9D8(void* self, char* name) {
    if (name != 0) {
        strncpy((char*)self + 0x8C, name, 0x7F);
        *(char*)((char*)self + 0x10B) = 0;
    } else {
        *(char*)((char*)self + 0x8C) = 0;
    }
    if (name != 0 && *name != 0)
        lbl_801F4A88 = (char*)self + 0x8C;
}
