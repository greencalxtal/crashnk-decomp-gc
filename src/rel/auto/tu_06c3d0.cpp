// REL unit .text 0x6C3D0..0x6C3DC: store a word in the bound object.

extern "C" void fn_1_6C3D0(char* self, int value) {
    *(int*)(*(char**)self + 0x58) = value;
}
