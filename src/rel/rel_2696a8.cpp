// REL unit .text 0x2696A8..0x2698A4 (carved from auto/tu_269098): container
// insert of one element.
//
// First the element is looked up in one of three parallel containers of the
// owner, selected by the top bits of a flag byte reached through arg+0x18: if
// it is already registered the function returns. Otherwise it calls arg's
// vtable +0x20 with the owner's +0x14 float, bumps the owner's counter, asks
// the selected container to grow by one, lets the arg validate itself
// (fn_1_2A6C20) and, when that returns zero, inserts a {owner, 0} key through
// fn_1_231E50.
//
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_269098.s; every call's
// arguments were traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
void fn_1_23A1C8(void* list, void* end, int count, void* value);
int fn_1_2A6C20(void* arg, void* self);
void fn_1_231E50(void* list, void* end, int count, void* value);
}

// Find a pointer in the container at base/count (both word arrays).
static int contains(char* self, int count_off, int base_off, void* arg) {
    u32 want = (u32)arg;
    u32* it = *(u32**)(self + base_off);
    u32* end = it + *(int*)(self + count_off);
    for (; it != end; it++)
        if (*it == want) return 1;
    return 0;
}

extern "C" void fn_1_2696A8(void* self, void* arg) {
    char* s = (char*)self;
    char* a = (char*)arg;
    u8 flag = *(u8*)(*(char**)(a + 0x18) + 0x18);

    if (flag & 0x80) {
        if (contains(s, 0x38, 0x3C, arg)) return;
    } else {
        if (contains(s, 0x2C, 0x30, arg)) return;
        if (contains(s, 0x20, 0x24, arg)) return;
    }

    {
        typedef void (*VFn)(void*, float);
        ((VFn)(*(void***)a)[8])(arg, *(float*)(s + 0x14));
    }
    *(u8*)(s + 0x184) = 0;
    *(int*)(s + 0x40) += 1;

    flag = *(u8*)(*(char**)(a + 0x18) + 0x18);
    if (flag & 0x80) {
        fn_1_23A1C8(s + 0x34, *(char**)(s + 0x3C) + *(int*)(s + 0x38) * 4, 1, &arg);
    } else if (flag & 0x40) {
        fn_1_23A1C8(s + 0x1C, *(char**)(s + 0x24) + *(int*)(s + 0x20) * 4, 1, &arg);
    } else {
        fn_1_23A1C8(s + 0x28, *(char**)(s + 0x30) + *(int*)(s + 0x2C) * 4, 1, &arg);
    }

    if (fn_1_2A6C20(arg, self) != 0) return;

    struct Key {
        void* obj;
        u32 word;
    } key;
    key.obj = self;
    key.word = 0;
    fn_1_231E50(a + 8, *(char**)(a + 0x10) + *(int*)(a + 0xC) * 8, 1, &key);
}
