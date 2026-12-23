// REL unit .text 0x60F48..0x61130 (cold, "Unidentified race code"): two
// copies of one slot setter. Each looks up a refcounted entry in a
// three-level table (ctx->0x0 -> ->0x1C -> ->0x20 -> ->0x10[idx] -> ->0x30
// -> ->0x10[ctx->0x54]), takes a ref on it into obj+0xCC, then takes a ref on
// ctx->0x0 into obj+0xD0. The ctx offset is 0x3C for fn_1_60F48 and 0x38 for
// fn_1_6103C.
//
// EQUIVALENT, not matching: the shared helper is written as plain C.

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" void fn_800590E4(void* p);

// Replace obj[off] with ref: ref gets a count, the old entry drops one and is
// freed when its low 23 count bits reach zero.
static inline void setSlot(u8* obj, u32 off, u8* ref) {
    if (ref) {
        *(u32*)(ref + 4) += 1;
    }
    u8* old = *(u8**)(obj + off);
    if (old) {
        *(u32*)(old + 4) -= 1;
        if ((*(u32*)(old + 4) & 0x7FFFFF) == 0) {
            fn_800590E4(old);
        }
    }
    *(u8**)(obj + off) = ref;
}

static inline void fillSlots(u8* self, u32 ctxOff, u8** src, u32 idx) {
    u8* obj = *src;
    u8* x = *(u8**)(*(u8**)(self + ctxOff));
    u8* t = *(u8**)(x + 0x1C);
    t = *(u8**)(t + 0x20);
    u8** arr = *(u8***)(t + 0x10);
    u8* f = *(u8**)(arr[idx] + 0x30);
    u8** tbl = *(u8***)(f + 0x10);
    u8* entry = tbl[*(u32*)(x + 0x54)];
    setSlot(obj, 0xCC, entry);

    u8* ctx2 = *(u8**)(self + ctxOff);
    u8* x2 = *(u8**)ctx2;
    u8* obj2 = *src;
    setSlot(obj2, 0xD0, x2);
}

extern "C" void fn_1_60F48(u8* self, u8** src, u32 idx) {
    fillSlots(self, 0x3C, src, idx);
}

extern "C" void fn_1_6103C(u8* self, u8** src, u32 idx) {
    fillSlots(self, 0x38, src, idx);
}
