// REL unit .text 0x13AEC4..0x13AF40 (inside auto/tu_13acc8): remove the first
// list node whose key matches and release it through the owner's vtable slot
// 0x2C.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef void (*ReleaseFn)(char* owner, char* node);

extern "C" {
void fn_1_13AEC4(char* list, unsigned int key);
}

void fn_1_13AEC4(char* list, unsigned int key) {
    char* prev = 0;
    char* node = *(char**)(list + 4);
    while (node != 0) {
        if (*(unsigned int*)node == key) {
            if (prev != 0)
                *(char**)(prev + 4) = *(char**)(node + 4);
            else
                *(char**)(list + 4) = *(char**)(node + 4);
            char* owner = *(char**)list;
            ReleaseFn release = (ReleaseFn)(*(void**)((char*)*(void**)owner + 0x2C));
            release(owner, node);
            break;
        }
        prev = node;
        node = *(char**)(node + 4);
    }
}
