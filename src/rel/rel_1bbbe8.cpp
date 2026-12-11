// REL unit .text 0x1BBBE8..0x1BBC40 (inside auto/tu_1bb4c4): releases the
// object held at +0x10 and resets the slot.

extern "C" {
void fn_1_1BBF64(void*);
void fn_1_1A782C(void*, int);
void fn_1_1B8E20(void*);
void fn_1_1B8878(void);
}

extern "C" void fn_1_1BBBE8(char* self) {
    fn_1_1BBF64(self);
    void* obj = *(void**)(self + 0x10);
    fn_1_1A782C(obj, -1);
    fn_1_1B8E20(obj);
    *(void**)(self + 0x10) = 0;
    fn_1_1B8878();
}
