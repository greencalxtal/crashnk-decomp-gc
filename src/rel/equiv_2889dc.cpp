// REL unit .text 0x2889DC..0x288BF4 (Havok physics): reset of the two 16-byte
// Havok pair slots at +0x4C and +0x58 and the rebuild of the +0x2C list.
//
// fn_1_2889DC(self) runs twice (stride 0x10): sums the virtual slot 0x54 over
// the self->24 array, passes the sum to fn_1_2574E0(slot + 4, sum,
// &lbl_1_data_36488) for the +0x4C and +0x58 slot, then copies slot[0xC] to
// slot[0].
// fn_1_288A9C(self) is the same with a zero sum.
// fn_1_288B24(self) clears +0x30, then for every pointer in the +0x28 array
// whose body flag byte +0x18 has 0x40 or 0x20 set appends the pointer to the
// +0x2C list through fn_1_23A1C8(list, end, 1, &p).
// fn_1_288BC0(self, cell) stores the cell at +0x5C/+0x60 and into the
// +0x40 ring at index +0x68.
// Read from build/GCNE7D/main_rel/asm/auto/tu_2889dc.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

struct Cell {
    s32 i;  // 0x0
    f32 f;  // 0x4
};

extern "C" u8 lbl_1_data_36488[];
extern "C" void fn_1_2574E0(void* p, u32 value, void* desc);
extern "C" void fn_1_23A1C8(void* vec, void* pos, u32 n, void* item);

extern "C" void fn_1_2889DC(void* self_) {
    u8* self = (u8*)self_;
    for (s32 k = 0; k < 2; k++) {
        s32 n = (s32)W(self, 0x24);
        u32 sum = 0;
        for (s32 i = 0; i < n; i++) {
            void** vt = *(void***)self;
            sum += ((u32 (*)(void*, s32))vt[21])(self, i);
        }
        u8* a = (u8*)P(self, 0x4C) + 16 * k;
        fn_1_2574E0(a + 4, sum, lbl_1_data_36488);
        W(a, 0) = W(a, 0xC);
        u8* b = (u8*)P(self, 0x58) + 16 * k;
        fn_1_2574E0(b + 4, sum, lbl_1_data_36488);
        W(b, 0) = W(b, 0xC);
    }
}

extern "C" void fn_1_288A9C(void* self_) {
    u8* self = (u8*)self_;
    for (s32 k = 0; k < 2; k++) {
        u8* a = (u8*)P(self, 0x4C) + 16 * k;
        fn_1_2574E0(a + 4, 0, lbl_1_data_36488);
        W(a, 0) = W(a, 0xC);
        u8* b = (u8*)P(self, 0x58) + 16 * k;
        fn_1_2574E0(b + 4, 0, lbl_1_data_36488);
        W(b, 0) = W(b, 0xC);
    }
}

extern "C" void fn_1_288B24(void* self_) {
    u8* self = (u8*)self_;
    W(self, 0x30) = 0;
    u32* p = (u32*)P(self, 0x28);
    u32* end = (u32*)((u8*)p + 4 * W(self, 0x24));
    while (p != end) {
        void* body = (void*)*p;
        if ((B(body, 0x18) & 0x60) != 0)
            fn_1_23A1C8(self + 0x2C, (u8*)P(self, 0x34) + 4 * W(self, 0x30), 1,
                        p);
        p++;
    }
}

extern "C" void fn_1_288BC0(void* self_, Cell* cell) {
    u8* self = (u8*)self_;
    W(self, 0x5C) = W(cell, 0);
    F(self, 0x60) = F(cell, 4);
    Cell* q = (Cell*)((u8*)P(self, 0x40) + 8 * W(self, 0x68));
    q->i = (s32)W(self, 0x5C);
    q->f = F(self, 0x60);
}
