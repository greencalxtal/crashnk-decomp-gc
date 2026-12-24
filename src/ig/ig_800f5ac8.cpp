// ig unit .text 0x800F5AC8-0x800F5AD0: byte setter for +0x24.

extern "C" void fn_800F5AC8(void* self, unsigned char value) {
    *(unsigned char*)((char*)self + 0x24) = value;
}
