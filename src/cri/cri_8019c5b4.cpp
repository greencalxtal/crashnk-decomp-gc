// cri unit .text 0x8019C5B4-0x8019C5BC: s16 field read.

extern "C" {
short fn_8019C5B4(void* arg0) {
    return *(short*)((char*)arg0 + 0x24);
}
}
