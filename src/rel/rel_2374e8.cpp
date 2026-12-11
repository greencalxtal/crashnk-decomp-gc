// REL unit .text 0x2374E8..0x2375F4 (inside auto/tu_2374e8): constructor and
// destructor of a 0x200-byte allocated object.
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_3CF0[];
extern char lbl_1_data_340D0[];
void* fn_1_236CD0(int size, int align, void* src);
void fn_1_236D24(void*);
void fn_1_236F64(void*, void*, int);
}

extern "C" void* fn_1_2374E8(char* self, void* arg, char flag) {
    *(void**)self = lbl_1_data_3CF0;
    *(void**)self = lbl_1_data_340D0;
    *(void**)(self + 8) = arg;
    *(char*)(self + 0xC) = flag;
    *(void**)(self + 0x10) = fn_1_236CD0(0x200, 3, (void*)(int)flag);
    return self;
}

extern "C" void* fn_1_237544(char* self, short mode) {
    if (self != 0) {
        *(void**)self = lbl_1_data_340D0;
        if (*(void**)(self + 0x10) != 0)
            fn_1_236D24(*(void**)(self + 0x10));
        if (*(char*)(self + 0xC) != 0) {
            char* obj = *(char**)(self + 8);
            if (obj != 0)
                (*(void (**)(char*, int))(*(char**)obj + 8))(obj, 1);
        }
        *(void**)self = lbl_1_data_3CF0;
        if (mode > 0)
            fn_1_236F64(self, *(void**)(self + 4), 3);
    }
    return self;
}
