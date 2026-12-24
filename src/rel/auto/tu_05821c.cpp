// main_rel unit .text 0x5821C-0x58234
// Clear the 0x158 slot of self when it holds a2 (compare-and-clear).

extern "C" void fn_1_5821C(void* self, void* a2) {
    unsigned long* slot = (unsigned long*)((char*)self + 0x158);
    if ((unsigned long)a2 != *slot) {
        return;
    }
    *slot = 0;
}
