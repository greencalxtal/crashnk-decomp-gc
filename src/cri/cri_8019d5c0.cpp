// cri unit .text 0x8019D5C0-0x8019D5CC: clear one flag byte.

extern "C" {
void fn_8019D5C0(void* arg0) {
    *((char*)arg0 + 1) = 0;
}
}
