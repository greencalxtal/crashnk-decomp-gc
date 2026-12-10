// REL unit .text 0x103814..0x103858 (carved from auto/tu_103174).
//
// Takes the object at self+0x294 -> +0x1C -> +0x10 -> +4 and runs
// fn_1_214160 then fn_1_214288 on it.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_214160(void*);
void fn_1_214288(void*);

void fn_1_103814(void* self) {
    void* a = *(void**)((char*)self + 0x294);
    void* b = *(void**)((char*)a + 0x1C);
    void* c = *(void**)((char*)b + 0x10);
    void* d = *(void**)((char*)c + 4);
    fn_1_214160(d);
    fn_1_214288(d);
}
}
