// REL unit .text 0x1EEBF4-0x1EECA8: drains the child at self+0x1c through vtable
// slots 0x50 (count) and 0x54 (pop), hands each popped entry to fn_8011318C, then
// sets the done flag at +0x14.

typedef unsigned char u8;
typedef signed int s32;

#define FLD(p, off) (*(void**)((u8*)(p) + (off)))
#define VFN(o, off) (((void**)(*(void**)(o)))[(off) / 4])

extern "C" {
extern void* lbl_802408D8;
u8 fn_8005A5AC(void* obj, void* meta);
s32 fn_8011318C(void* a, void* b);
}

extern "C" void fn_1_1EEBF4(void* self) {
    if (FLD(self, 0x1c)) {
        while (((s32 (*)(void*))VFN(FLD(self, 0x1c), 0x50))(FLD(self, 0x1c)) > 0) {
            void* o = FLD(self, 0x1c);
            void* c = ((void* (*)(void*, void*))VFN(o, 0x54))(o, 0);
            if (c && (fn_8005A5AC(c, lbl_802408D8) & 0xFF) == 0) c = 0;
            fn_8011318C(c, o);
        }
    }
    *(u8*)((u8*)self + 0x14) = 1;
}
