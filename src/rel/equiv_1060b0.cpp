// REL unit .text 0x1060B0..0x106180 (game audio, sound-bank object): releases
// the third handle array. Split from equiv_105acc.cpp.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): register allocation differs.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))

typedef void (*VFn)(void*, void*);
#define VFN(o, slot) (*(VFn*)((u8*)(o) + (slot)))

extern "C" void* lbl_1_bss_730;

extern "C" void fn_1_106A44(void* a, s32 b);
extern "C" void* fn_1_136A10(void* a, s32 b);

extern "C" void fn_1_1060B0(void* self) {
    if (W(self, 0x2AC) != 0) {
        void** h = (void**)fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
        s32 i = S(self, 0x2B4) - 1;
        s32 off = i * 4;
        while (i >= 0) {
            fn_1_106A44(*(void**)(W(self, 0x2B0) + off), -1);
            VFN(*h, 0x2C)(h, *(void**)(W(self, 0x2B0) + off));
            i -= 1;
            off -= 4;
        }
        VFN(*h, 0x2C)(h, (void*)W(self, 0x2AC));
        W(self, 0x2AC) = 0;
        W(self, 0x2B0) = 0;
    }
    W(self, 0x2B4) = 0;
}
