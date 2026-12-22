// REL unit .text 0x19824..0x1983C (Camera): sets the camera's reset byte 0x14
// (read by fn_1_19B14) when it is not the current one.

typedef unsigned char u8;

extern "C" u8 fn_1_19824(void* self, u8 isCurrent) {
    *(bool*)((char*)self + 0x14) = !isCurrent;
    return 1;
}
