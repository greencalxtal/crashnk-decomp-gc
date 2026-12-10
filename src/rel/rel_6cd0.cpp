// REL unit .text 0x6CD0..0x6D24 (carved from auto/tu_006944).
//
// When the object at self+0x5DCC is ready and the +0x5DD0 flag is clear,
// runs fn_1_138D64 and fn_1_138D58 on it.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" {
u8 fn_1_138CE8(void*);
void fn_1_138D64(void*);
void fn_1_138D58(void*);

void fn_1_6CD0(char* self) {
    void* obj = *(void**)(self + 0x5DCC);
    if (!fn_1_138CE8(obj))
        return;
    if (*(u8*)(self + 0x5DD0) != 0)
        return;
    fn_1_138D64(*(void**)(self + 0x5DCC));
    fn_1_138D58(*(void**)(self + 0x5DCC));
}
}
