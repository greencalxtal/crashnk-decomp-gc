// REL unit .text 0x250688..0x2506A8 (from tu_250688).
//
// fn_1_250688(arg0, arg1): *(arg0+0)=0, *(arg0+4)=0 (r5=0 first),
// *(u8*)(arg0+8)=*arg1 (lbz through r4), then *(void**)(arg0+8) =
// arg0+4 overwrites the byte (both stores kept, as in retail).
// The solved caller rel_24f604 passes a third argument that the
// retail prologue overwrites with li r5,0; this definition uses
// the two registers retail reads (r3, r4).
//
// EQUIVALENT (docs/EQUIVALENT.md): scheduling differs.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" void fn_1_250688(void* arg0, u8* arg1);

extern "C" void fn_1_250688(void* arg0, u8* arg1) {
    *(void**)arg0 = 0;
    *(void**)((char*)arg0 + 4) = 0;
    *(u8*)((char*)arg0 + 8) = *arg1;
    *(void**)((char*)arg0 + 8) = (char*)arg0 + 4;
}
