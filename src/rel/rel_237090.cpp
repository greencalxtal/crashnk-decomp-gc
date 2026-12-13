// REL unit .text 0x237090..0x2371A4: global-object teardown.
// When self's +8 size word has no sign bit and the size class
// fits the pool at lbl_1_bss_60EF8, decrement the class count,
// stamp the magic at +4 of the +0 object and push it onto the
// class free list at +0x18; otherwise hand it to the pool
// object's slot 0x10/0xC (or the +4 object's slot 0xC). A
// positive flag then calls fn_80006E00.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;

extern char lbl_1_bss_60EF8[];

extern "C" {
void fn_80006E00(void* p);
}

extern "C" void* fn_1_237090(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        u32 w8 = *(u32*)(arg0 + 8);
        if ((w8 & 0x80000000) == 0) {
            char* obj0 = *(char**)(arg0 + 0);
            if (obj0 != 0) {
                u32 size = (w8 & 0x7FFFFFFF) << 4;
                if (size <= 0x200) {
                    s32 idx = *(s8*)(lbl_1_bss_60EF8 + 0x78 + size) * 4;
                    *(s32*)(lbl_1_bss_60EF8 + 0x27C + idx) -= 1;
                    *(u32*)(obj0 + 4) = 0x03425234;
                    *(void**)(obj0 + 0) = *(void**)(lbl_1_bss_60EF8 + 0x18 + idx);
                    *(void**)(lbl_1_bss_60EF8 + 0x18 + idx) = obj0;
                } else {
                    void* pool0 = *(void**)(lbl_1_bss_60EF8 + 0);
                    u32 r = ((u32 (**)(void*, void*))*(void**)pool0)[0x10 / 4](pool0, obj0);
                    if ((r & 0xFF) != 0) {
                        ((void (**)(void*, void*))*(void**)pool0)[0xC / 4](pool0, obj0);
                    } else {
                        void* pool4 = *(void**)(lbl_1_bss_60EF8 + 4);
                        ((void (**)(void*, void*))*(void**)pool4)[0xC / 4](pool4, obj0);
                    }
                }
            }
        }
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}
