// REL unit .text 0x12870..0x128F8 (inside auto/tu_12014): update the three
// +0xC sub-objects: if the first query is true, stop them and run the third
// method.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char (*UCharFn)(char*);
typedef void (*VoidCharFn)(char*);
typedef void (*VoidCharIntFn)(char*, int);

extern "C" {
void fn_1_12870(char* self);
}

void fn_1_12870(char* self) {
    for (int i = 0; i < 3; i++) {
        char* obj = *(char**)(self + 0xC);
        UCharFn query = (UCharFn)(*(void**)((char*)*(void**)obj + 0x2A4));
        if (query(obj) != 0) {
            char* o2 = *(char**)(self + 0xC);
            VoidCharIntFn stop = (VoidCharIntFn)(*(void**)((char*)*(void**)o2 + 0x2B0));
            stop(o2, 3);
            char* o3 = *(char**)(self + 0xC);
            VoidCharFn reset = (VoidCharFn)(*(void**)((char*)*(void**)o3 + 0x2A8));
            reset(o3);
        }
    }
}
