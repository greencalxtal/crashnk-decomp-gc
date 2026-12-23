// REL unit .text 0x288648..0x2886F4 (carved from auto/tu_288648): a virtual
// forwarder (0x288648) and a per-frame slot update (0x288674) on a Havok
// object. Class names are placeholders: only offsets, vtable slots and call
// targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#define VSLOT(p, off) ((*(void***)(p))[(off) / 4])

extern "C" {
void fn_1_288648(char* self);
int fn_1_288674(char* self);
}

void fn_1_288648(char* self) {
    ((void (*)(char*))VSLOT(self, 0x44))(self);
}

// Cycles the index at +0x68 between 0 and 1 (it becomes 1 when it was 0),
// passes the element at +0x4C + index * 16 to the sub-object at +0x14, then
// copies the element at +0x40 + index * 8 into +0x5C / +0x60.
int fn_1_288674(char* self) {
    *(unsigned int*)(self + 0x68) = (*(unsigned int*)(self + 0x68) == 0);
    char* elem16 = *(char**)(self + 0x4C) + *(unsigned int*)(self + 0x68) * 16;
    ((void (*)(char*, char*))VSLOT(self + 0x14, 0x10))(self + 0x14, elem16);

    char* elem = *(char**)(self + 0x40) + *(unsigned int*)(self + 0x68) * 8;
    *(unsigned int*)(self + 0x5C) = *(unsigned int*)elem;
    *(float*)(self + 0x60) = *(float*)(elem + 4);
    return 1;
}
