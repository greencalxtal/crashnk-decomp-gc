// REL unit .text 0x26A1A0..0x26A2F4 (Havok physics): teardown and per-frame
// dispatch of a holder.
//
// fn_1_26A1A0(self) releases the three sub-objects at +0xEC, +0xF8 and +0xC8
// (fn_1_383CC twice, fn_1_382F8 once).
// fn_1_26A1E0(self, sink) walks count +0xF0 / array +0xF4 of 8-byte pairs,
// passes each pair to fn_1_270D60(self, &pair) and then, when sink is not
// null, calls sink's vtable slot 0x0C with a stack value object built from the
// pair and two constant addresses.
//
// The value object at sp+0x10 is 0x14 bytes: a data pointer (constant
// lbl_1_data_36244) at +0, a word read out of lbl_1_rodata_1B408 at +8 and the
// two pair words at +0xC/+0x10. Retail never writes +4 of that object, so it
// passes an uninitialised stack word to the sink (documented in
// docs/EQUIVALENT.md). The stores to +0 after the call (lbl_1_data_36244,
// lbl_1_data_3CFC, lbl_1_data_3CF0) are dead stack writes of the temporary's
// destructor and are omitted.
// Read from build/GCNE7D/main_rel/asm/auto/tu_26a1a0.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets and
// vtable slot; register choices and stack layout differ.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" u32 lbl_1_data_36244;
extern "C" u32 lbl_1_data_3CF0;
extern "C" u32 lbl_1_data_3CFC;
extern "C" u32 lbl_1_rodata_1B400;
extern "C" u32 lbl_1_rodata_1B408;

extern "C" void fn_1_383CC(void* p);
extern "C" void fn_1_382F8(void* p);
extern "C" void fn_1_270D60(void* self, void* pair);

struct Value {
    void* data;  // +0x00: constant lbl_1_data_36244
    u32 uninit;  // +0x04: retail leaves this word uninitialised
    u32 c;       // +0x08: word read from lbl_1_rodata_1B408
    u32 a;       // +0x0C: pair word 0
    u32 b;       // +0x10: pair word 1
};

typedef void (*VtFn)(void* self, void* value);

extern "C" void fn_1_26A1A0(void* self) {
    fn_1_383CC((u8*)self + 0xEC);
    fn_1_382F8((u8*)self + 0xF8);
    fn_1_383CC((u8*)self + 0xC8);
}

extern "C" void fn_1_26A1E0(void* self, void* sink) {
    u32* p = (u32*)P(self, 0xF4);
    u32* end = (u32*)((u8*)p + 8 * W(self, 0xF0));
    while (p != end) {
        u32 pair[2];
        pair[0] = p[0];
        pair[1] = p[1];
        fn_1_270D60(self, pair);
        if (sink != 0) {
            Value v;
            v.data = (void*)&lbl_1_data_3CF0;
            v.c = lbl_1_rodata_1B400;
            v.data = (void*)&lbl_1_data_3CFC;
            v.data = (void*)&lbl_1_data_36244;
            v.a = p[0];
            v.b = p[1];
            v.c = lbl_1_rodata_1B408;
            void** vt = *(void***)sink;
            ((VtFn)vt[3])(sink, &v);
        }
        p += 2;
    }
}
