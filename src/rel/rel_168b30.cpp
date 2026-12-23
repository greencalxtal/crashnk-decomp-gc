// REL unit .text 0x168B30..0x168BC0 (inside auto/tu_168a9c): construct the
// object, replace its handle and store a microsecond timestamp.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_1E128[];
void fn_1_16874C(char* self, void* allocator);
void fn_800590E4(void* block);
void* fn_80070994(int arg);
long long fn_1_4C3F8(void);
}

extern "C" char* fn_1_168B30(char* self, void* allocator) {
    fn_1_16874C(self, allocator);
    *(void**)(self + 0x4) = lbl_1_data_1E128;
    *(void**)(self + 0x30) = 0;
    char* handle = *(char**)(self + 0x30);
    if (handle != 0) {
        *(int*)(handle + 0x4) = *(int*)(handle + 0x4) - 1;
        if ((*(unsigned*)(handle + 0x4) & 0x7FFFFF) == 0) {
            fn_800590E4(handle);
        }
    }
    *(void**)(self + 0x30) = fn_80070994(0);
    *(int*)(self + 0x2C) = (int)(fn_1_4C3F8() / 1000000);
    return self;
}
