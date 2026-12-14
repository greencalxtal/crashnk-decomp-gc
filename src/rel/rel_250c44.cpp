// REL unit .text 0x250C44..0x250C68 (from tu_250c44).
//
// fn_1_250C44(arg0, arg1): if (u8)*(arg0+0xEC)==0 && arg1!=0:
// *(u8*)(arg0+0xEC)=1. Return *(void**)(arg0+0x150) (lwz r3 at
// the tail, both branches converge there).
//
// EQUIVALENT (docs/EQUIVALENT.md): scheduling differs.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" void* fn_1_250C44(void* arg0, u32 arg1);

extern "C" void* fn_1_250C44(void* arg0, u32 arg1) {
    if (*(u8*)((char*)arg0 + 0xEC) == 0 && arg1 != 0) {
        *(u8*)((char*)arg0 + 0xEC) = 1;
    }
    return *(void**)((char*)arg0 + 0x150);
}
