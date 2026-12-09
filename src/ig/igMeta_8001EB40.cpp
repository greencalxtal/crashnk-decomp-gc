// Engine unit .text 0x8001EB40..0x8001EC48: stores a name string when it is
// not empty (3 functions). Flags: cflags_engine in configure.py (GC/2.7).

extern "C" char* strncpy(char* dst, const char* src, unsigned long n);

extern "C" void fn_8001EB40(void* self, char* name) {
    if (name != 0 && *name != 0) {
        strncpy((char*)self + 0x20C, name, 0x7F);
        *(char*)((char*)self + 0x28B) = 0;
    } else {
        *(char*)((char*)self + 0x20C) = 0;
    }
}

extern "C" void fn_8001EB9C(void* self, char* name) {
    if (name != 0 && *name != 0) {
        strncpy((char*)self + 0x28C, name, 0x7F);
        *(char*)((char*)self + 0x30B) = 0;
    } else {
        *(char*)((char*)self + 0x28C) = 0;
    }
}

extern "C" void fn_8001EBF8(void* self, char* name) {
    if (name != 0) {
        strncpy((char*)self + 0x30C, name, 0x7F);
        *(char*)((char*)self + 0x38B) = 0;
    } else {
        *(char*)((char*)self + 0x30C) = 0;
    }
}
