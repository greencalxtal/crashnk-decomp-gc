// main_rel unit .text 0x2A954-0x2A9DC
// Dispatches an event id to one of three listeners.

extern "C" void* lbl_1_bss_28B0[];

struct Listener {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void run(void* stream);   // +0x18
};

extern "C" void fn_1_2A954(char* self, void* stream) {
    char* obj = (char*)lbl_1_bss_28B0[0];
    switch (*(unsigned short*)(self + 0x10)) {
    case 0x15:
        ((Listener*)(obj + 0x248))->run(stream);
        break;
    case 0x16:
        ((Listener*)(obj + 0x174))->run(stream);
        break;
    case 0x17:
        ((Listener*)(obj + 0x25c))->run(stream);
        break;
    }
}
