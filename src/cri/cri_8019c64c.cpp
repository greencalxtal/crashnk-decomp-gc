// cri unit .text 0x8019C64C-0x8019C654: s16 field read.

extern "C" {
short fn_8019C64C(void* arg0) {
    return *(short*)((char*)arg0 + 0x98);
}
}
