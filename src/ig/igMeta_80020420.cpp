// Engine unit .text 0x80020420..0x80020490: grow a one-element array on
// demand and give it its default value (1 function). Retail name unknown; it
// keeps its fn_ symbol. Flags: cflags_engine in configure.py (GC/2.7).

typedef unsigned int igU32;

struct Container {
    char _00[8];
    int _08;
    int _0C;
    void** _10;
};

extern "C" void fn_800282F4(void* self, int a, int size);
extern "C" igU32 lbl_801F1160;

extern "C" void* fn_80020420(Container* self) {
    if (self->_0C >= 1)
        self->_08 = 1;
    else
        fn_800282F4(self, 1, 4);
    if (self->_08 != 0) {
        if (self->_08 > 0)
            *(igU32*)self->_10 = lbl_801F1160;
    }
    return self->_10;
}
