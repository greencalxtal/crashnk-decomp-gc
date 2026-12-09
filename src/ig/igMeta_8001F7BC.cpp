// Engine unit .text 0x8001F7BC..0x8001F89C: clear two growable arrays
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// Each array is emptied (count = 0 when the capacity is known, else the
// storage is resized) and then shrunk when it has no element. The second one
// is only touched while its pointer exists; the retail code re-reads both
// fields from the owner for every statement, so the source keeps the member
// accesses inline.

struct Container {
    char _00[8];
    int _08;
    int _0C;
    void** _10;
};

struct Owner {
    char _00[0x10];
    Container* _10;
    Container* _14;
};

extern "C" void fn_800282F4(void* self, int a, int size);
extern "C" void fn_800281F0(void* self, int a, int size);

extern "C" void fn_8001F7BC(Owner* self) {
    if (self->_10->_0C >= 0)
        self->_10->_08 = 0;
    else
        fn_800282F4(self->_10, 0, 4);
    if (self->_10->_08 <= 0)
        fn_800281F0(self->_10, 0, 4);

    if (self->_14->_0C >= 0)
        self->_14->_08 = 0;
    else
        fn_800282F4(self->_14, 0, 4);
    if (self->_14 != 0) {
        if (self->_14->_0C >= 0)
            self->_14->_08 = 0;
        else
            fn_800282F4(self->_14, 0, 4);
        if (self->_14->_08 <= 0)
            fn_800281F0(self->_14, 0, 4);
    }
}
