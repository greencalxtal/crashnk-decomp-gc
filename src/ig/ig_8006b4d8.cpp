// ig unit .text 0x8006B4D8-0x8006B514: releases the table held at self+8.
extern "C" void fn_8004683C(void* table, int value);

extern "C" void fn_8006B4D8(void* self) {
    fn_8004683C(*(void**)((char*)self + 8), 1);
    *(void**)((char*)self + 8) = 0;
}
