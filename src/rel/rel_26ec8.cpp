// REL unit .text 0x26EC8..0x27180 (hot census, "Input and controls"):
// per-frame pad processing: manages the 8 pad slots at +0x20, syncs the
// rumble/audio state, then walks the active-object list at +0x3A4 and calls
// the per-object update slots.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same slot loop, list
// iterator (fn_1_26B3C/fn_1_269A0/fn_1_269AC), filter tests and vtable slots;
// register colouring and the iterator temporaries differ.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern "C" {
void fn_1_2DF48(void*);
void fn_1_2BAA4(void* a, s32 b, void* c);
void fn_1_16963C(void* p, s32 v);
void fn_1_169810(void* p, s32 v);
void fn_1_26B3C(void* out, void* list, s32 start, s32 mask);
void fn_1_269A0(void* out, void* node);
void fn_1_269AC(void* list, void* iter);
}

extern void* lbl_1_bss_950;
extern void* lbl_1_bss_48F78;
extern void* lbl_1_bss_28B0;

extern "C" void fn_1_26EC8(void* self_) {
    u8* self = (u8*)self_;
    if (A<u32>(self, 8) != 0) {
        fn_1_2DF48(A<void*>(self, 8));
        if (A<u8>(self, 0x3EC) != 0) {
            u8 all = 1;
            for (s32 i = 0; i < 8; i++) {
                u8* e = self + i * 0x70;
                if (A<u32>(e, 0x20) != 0 && A<u8>(e, 0x88) == 0) all = 0;
            }
            if (all != 0) {
                fn_1_2BAA4(A<void*>(self, 8), A<s32>(self, 0x3AC), B(self, 0x3A8));
                A<u8>(self, 0x3EC) = 0;
            }
            if (A<u8>(lbl_1_bss_950, 0x369) != 0) {
                fn_1_16963C(lbl_1_bss_48F78, 0);
                fn_1_169810(lbl_1_bss_48F78, 0);
            }
        } else if (A<u8>(lbl_1_bss_950, 0x369) != 0) {
            if (A<s32>(lbl_1_bss_28B0, 0x60) == 7) {
                fn_1_16963C(lbl_1_bss_48F78, 1);
                fn_1_169810(lbl_1_bss_48F78, 1);
            } else {
                fn_1_16963C(lbl_1_bss_48F78, 0);
                fn_1_169810(lbl_1_bss_48F78, 0);
            }
        }
    } else if (A<u8>(lbl_1_bss_950, 0x369) != 0) {
        fn_1_16963C(lbl_1_bss_48F78, 0);
        fn_1_169810(lbl_1_bss_48F78, 0);
    }

    u8 it0[0x10];
    fn_1_26B3C(it0, A<void*>(self, 0x3A4), -1, 0xFF);
    u8 it[0x10];
    A<u32>(it, 0) = A<u32>(it0, 0);
    A<u32>(it, 4) = A<u32>(it0, 4);
    A<u32>(it, 8) = A<u32>(it0, 8);
    A<u8>(it, 0xC) = A<u8>(it0, 0xC);

    for (;;) {
        void* cur;
        fn_1_269A0(&cur, A<void*>(it, 0));
        if (A<void*>(it, 4) == cur) break;
        void* obj = A<void*>(A<void*>(it, 4), 8);
        void** vt = (void**)A<void*>(obj, 4);
        if (((u8 (*)(void*))vt[0x10 / 4])(obj) != 0) {
            void* obj2 = A<void*>(A<void*>(it, 4), 8);
            void** vt2 = (void**)A<void*>(obj2, 4);
            ((void (*)(void*))vt2[0x14 / 4])(obj2);
            fn_1_269AC(A<void*>(self, 0x3A4), it);
            continue;
        }
        A<void*>(it, 4) = A<void*>(A<void*>(it, 4), 0);
        for (;;) {
            void* cur2;
            fn_1_269A0(&cur2, A<void*>(it, 0));
            if (A<void*>(it, 4) == cur2) break;
            void* obj2 = A<void*>(A<void*>(it, 4), 8);
            u32 filter = A<u32>(it, 8);
            if (filter == 0xFFFFFFFFu) break;
            if ((filter & A<u32>(obj2, 0xC)) != 0) break;
            if (A<u8>(it, 0xC) == A<u8>(obj2, 8)) break;
            A<void*>(it, 4) = A<void*>(A<void*>(it, 4), 0);
        }
    }
}
