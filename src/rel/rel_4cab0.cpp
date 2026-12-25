// REL unit .text 0x4CAB0..0x4CAB0+0x60 (inside auto/tu_04c6ec): arm the
// stream command block through the loader's vtable and run the main setup.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_4C764(void* arg0, int arg1, int arg2, int arg3, int arg4);
}

struct Source {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual int get(int a, int b); // 0x1C
};

extern "C" void fn_1_4CAB0(char* arg0) {
    int value = ((Source*)(arg0 + 0x14))->get(2, 0xD);
    fn_1_4C764(arg0, value, 5, 0, 8);
}
