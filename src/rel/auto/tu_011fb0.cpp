// main_rel unit .text 0x11FB0-0x12048
// Walks a child list owned by one of two pointers in self and calls its virtual slot 0x9c
// (entry 39) once per child, passing the child index and &self[0x18].

typedef void (*ChildFn)(void* obj, int index, void* arg);

extern "C" void fn_1_11FB0(unsigned char* self) {
    if (*(unsigned long*)(self + 0x2c) == 0) {
        return;
    }
    // +0x40 selects which of the two owner slots (+0x3c or +0x38) is used.
    void** slot = (*(int*)(self + 0x40) != 0) ? (void**)(self + 0x3c) : (void**)(self + 0x38);
    unsigned char* owner = (unsigned char*)*slot;
    void* list = *(void**)(owner + 0xc);
    if (list == 0) {
        return;
    }
    int count = *(int*)((unsigned char*)list + 0xc);
    for (int i = 0; i < count; i++) {
        // Reload the child each time: the call may change owner->0xc.
        void* obj = *(void**)(owner + 0xc);
        ((ChildFn)(*(void***)obj)[0x9c / 4])(obj, i, self + 0x18);
    }
}
