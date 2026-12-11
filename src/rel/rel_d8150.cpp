// REL unit .text 0xD8150..0xD81C8 (weapons: one function carved from the middle
// of auto unit tu_0d7e7c).
//
// fn_1_D8150 registers a value in a hash map: it takes the +0x54 field of the
// object at lbl_1_bss_730, asks fn_1_136A10 for handle 1, builds the entry with
// fn_1_C699C(handle, arg1, arg2), inserts it into the map at lbl_1_bss_967C with
// fn_1_2D6E8 and bumps the counter at self+0x18.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0d7e7c.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

extern "C" {

extern char lbl_1_bss_730[];
extern char lbl_1_bss_967C[];

void* fn_1_136A10(void* obj, int which);
void* fn_1_C699C(void* handle, void* arg1, void* arg2);
void fn_1_2D6E8(void* map, void* entry);

void fn_1_D8150(char* self, void* arg1, void* arg2) {
    void* handle = fn_1_136A10(*(void**)(*(char**)lbl_1_bss_730 + 0x54), 1);
    void* entry = fn_1_C699C(handle, arg1, arg2);
    fn_1_2D6E8(*(void**)lbl_1_bss_967C, entry);
    *(u32*)(self + 0x18) += 1;
}

}  // extern "C"
