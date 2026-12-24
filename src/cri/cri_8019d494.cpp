// cri unit .text 0x8019D494-0x8019D5B8: fills the per-object parameter block from the
// stream header (mode byte at +0x8, word at +0xC, half at +0x2A). Output slots are
// the caller's object fields (see fn_8019D3A8). Stack args arrive as 9, 10, 11.

extern "C" {
int fn_8019D494(unsigned char* arg0, int arg1, short* arg2, unsigned char* arg3, unsigned char* arg4,
                unsigned char* arg5, unsigned char* arg6, int* arg7, int* arg8, int* arg9, short* arg10) {
    int w;
    *arg2 = (short)(arg0[7] * 0x10);
    *arg6 = (unsigned char)((arg0[9] & 3) + 1);
    *arg7 = *(unsigned short*)(arg0 + 0x2A);
    unsigned char mode = arg0[8];
    if (mode == 0) {
        *arg4 = 0x10;
        *arg5 = (unsigned char)((signed char)*arg6 * 2);
        *arg9 = 1;
        w = *(int*)(arg0 + 0xC);
        *arg8 = (w + ((unsigned int)w >> 31)) >> 1;
        *arg10 = 0;
    } else if (mode == 1) {
        *arg4 = 8;
        *arg5 = *arg6;
        *arg9 = 1;
        *arg8 = *(int*)(arg0 + 0xC);
        *arg10 = 1;
    } else if (mode == 2 || mode == 3) {
        *arg4 = 4;
        *arg5 = *arg6;
        *arg9 = 2;
        *arg8 = *(int*)(arg0 + 0xC) * 2;
        *arg10 = 2;
    }
    *arg5 = 2;
    *arg9 = 1;
    w = *(int*)(arg0 + 0xC);
    *arg8 = (w + ((unsigned int)w >> 31)) >> 1;
    *arg4 = 0x10;
    *arg3 = 0xFF;
    return 0;
}
}
