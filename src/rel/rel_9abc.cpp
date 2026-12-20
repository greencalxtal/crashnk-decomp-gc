// REL unit .text 0x9ABC..0x9BA8 (was auto/tu_009abc.cpp): fn_1_9ABC, 236 B.
//
// Copies a state block of the object into a second slot at +0x90..+0xD0 (the
// words at +0x4C..+0x78, the bytes at +0x7C and +0x84/+0x85/+0x8C, the words
// at +0x80 and +0x88), then pushes the address of the object's +0x48 block
// into the queue at +0x118, and the +0x120 and +0x138 blocks into the queues
// at +0x130 and +0x140 (fn_1_9550 is Queue16::push). The word at +0x124 is
// copied to +0x128 and the byte at +0x13C to +0x13D between the pushes.
// Load and store order follows retail: the copies, the first push, the word
// copy, the second push, the byte copy, the third push.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_9550(void* queue, int value);

extern "C" void fn_1_9ABC(char* self) {
    *(unsigned int*)(self + 0x90) = *(unsigned int*)(self + 0x4C);
    *(unsigned int*)(self + 0x94) = *(unsigned int*)(self + 0x50);
    *(unsigned int*)(self + 0x98) = *(unsigned int*)(self + 0x54);
    *(unsigned int*)(self + 0x9C) = *(unsigned int*)(self + 0x58);
    *(unsigned int*)(self + 0xA0) = *(unsigned int*)(self + 0x5C);
    *(unsigned int*)(self + 0xA4) = *(unsigned int*)(self + 0x60);
    *(unsigned int*)(self + 0xA8) = *(unsigned int*)(self + 0x64);
    *(unsigned int*)(self + 0xAC) = *(unsigned int*)(self + 0x68);
    *(unsigned int*)(self + 0xB0) = *(unsigned int*)(self + 0x6C);
    *(unsigned int*)(self + 0xB4) = *(unsigned int*)(self + 0x70);
    *(unsigned int*)(self + 0xB8) = *(unsigned int*)(self + 0x74);
    *(unsigned int*)(self + 0xBC) = *(unsigned int*)(self + 0x78);
    *(unsigned char*)(self + 0xC0) = *(unsigned char*)(self + 0x7C);
    *(unsigned int*)(self + 0xC4) = *(unsigned int*)(self + 0x80);
    *(unsigned char*)(self + 0xC8) = *(unsigned char*)(self + 0x84);
    *(unsigned char*)(self + 0xC9) = *(unsigned char*)(self + 0x85);
    *(unsigned int*)(self + 0xCC) = *(unsigned int*)(self + 0x88);
    *(unsigned char*)(self + 0xD0) = *(unsigned char*)(self + 0x8C);

    fn_1_9550(*(void**)(self + 0x118), (int)(self + 0x48));

    *(unsigned int*)(self + 0x128) = *(unsigned int*)(self + 0x124);
    fn_1_9550(*(void**)(self + 0x130), (int)(self + 0x120));

    *(unsigned char*)(self + 0x13D) = *(unsigned char*)(self + 0x13C);
    fn_1_9550(*(void**)(self + 0x140), (int)(self + 0x138));
}
