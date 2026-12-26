// REL unit .text 0x20EB0..0x20EEC: forward the request's object to the
// singleton's 0x34 virtual slot.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" extern char lbl_1_bss_7178[];

extern "C" int fn_1_20EB0(char* self) {
    void* object = *(void**)self;
    void* singleton = *(void**)lbl_1_bss_7178;
    void* table = *(void**)((char*)singleton + 4);
    return ((int (*)(void*, void*))((void**)table)[0x34 / 4])((char*)singleton + 4, object);
}
