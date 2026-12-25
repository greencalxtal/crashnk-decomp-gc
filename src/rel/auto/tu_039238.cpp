// REL unit .text 0x39238..0x392DC (Front end: menu logic, saves, network setup).
// fn_1_39238 appends one 0x18-byte record to the list at self+0x154: the
// object from fn_1_208DC(lbl_1_bss_7178) is linked by fn_1_208F0, then the
// two words a/b and the 0x10-byte string c are stored in the record.
//
// EQUIVALENT, not matching (equivalents log): same calls, offsets and
// argument order as build/GCNE7D/main_rel/asm/auto/tu_039238.s; only register
// allocation differs. Names are local placeholders.

typedef unsigned char u8;
typedef signed int s32;

#define S(p, o) (*(s32*)((u8*)(p) + (o)))

extern "C" void* lbl_1_bss_7178;
extern "C" void* fn_1_208DC(void* list, void* index);  // list + index * 0x170 + 0x168
extern "C" void fn_1_208F0(void* list, s32 index, void* obj);
extern "C" void fn_1_13A368(u8* dst, const u8* src, s32 size);

// r4 is not read by the retail code.
extern "C" void fn_1_39238(u8* self, void* unused, s32 a, s32 b, const u8* c) {
    void* list = lbl_1_bss_7178;
    void* obj = fn_1_208DC(list, unused);
    fn_1_208F0(list, S(self, 0x154), obj);
    u8* rec = self + S(self, 0x154) * 0x18;
    S(rec, 0xF4) = a;
    S(self + S(self, 0x154) * 0x18, 0xF8) = b;
    fn_1_13A368(self + S(self, 0x154) * 0x18 + 0xFC, c, 0x10);
    S(self, 0x154) = S(self, 0x154) + 1;
}
