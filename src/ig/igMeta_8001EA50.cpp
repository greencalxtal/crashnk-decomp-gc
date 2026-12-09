// Engine unit .text 0x8001EA50..0x8001EB40: stores a name string (2 functions).
// Flags: cflags_engine in configure.py (GC/2.7).

extern "C" char* strncpy(char* dst, const char* src, unsigned long n);
extern "C" void* lbl_801F4A9C;
extern "C" void* lbl_801F4AD0;

extern "C" void fn_8001EA50(void* self, char* name) {
    if (name != 0) {
        strncpy((char*)self + 0x10C, name, 0x7F);
        *(char*)((char*)self + 0x18B) = 0;
    } else {
        *(char*)((char*)self + 0x10C) = 0;
    }
    if (name != 0 && *name != 0)
        lbl_801F4A9C = (char*)self + 0x10C;
}

extern "C" void fn_8001EAC8(void* self, char* name) {
    if (name != 0) {
        strncpy((char*)self + 0x18C, name, 0x7F);
        *(char*)((char*)self + 0x20B) = 0;
    } else {
        *(char*)((char*)self + 0x18C) = 0;
    }
    if (name != 0 && *name != 0)
        lbl_801F4AD0 = (char*)self + 0x18C;
}
