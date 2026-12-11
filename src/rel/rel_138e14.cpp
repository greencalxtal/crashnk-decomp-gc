// REL unit .text 0x138E14..0x138E64 (inside auto/tu_138d64): creates the
// default object through fn_8006666C and calls its virtual slot 0x50 on a
// stack temporary, then returns self.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned int u32;

extern "C" {
void* fn_8006666C(int);
}

extern "C" void* fn_1_138E14(char* self) {
    *(void**)self = fn_8006666C(0);
    void* obj = *(void**)self;
    u32 tmp[8];
    ((void (*)(void*, void*))(*(void***)obj)[0x50 / 4])(tmp, obj);
    return self;
}
