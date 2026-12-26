// REL unit .text 0x6C3DC..0x6C40C (carved from auto/tu_06bd3c).
//
// Forwards (self->[0]->[0x1C], self->[0], arg) to fn_1_184040.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int fn_1_184040(void*, void*, void*);

int fn_1_6C3DC(void* self, void* arg) {
    void* node = *(void**)self;
    return fn_1_184040(*(void**)((char*)node + 0x1C), node, arg);
}
}
