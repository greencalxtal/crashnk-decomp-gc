// REL unit .text 0x288DF0..0x288F14 (carved from auto/tu_288df0): two resize
// helpers for Havok vectors. 0x288DF0 resizes a vector of 8-byte records
// (fills with {0, 1.0f - frac}, erases the tail); 0x288E64 resizes a vector of
// 16-byte records (fills a temporary, frees its +0xC pointer afterwards).
// Vector layout: +0 (unused here), +4 count, +8 data.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_rodata_1AD48[];

void fn_1_236D24(void* p);
void fn_1_289C4C(char* vec, char* pos, unsigned int n, const void* value);
void fn_1_289AFC(char* vec, char* first, char* last);
void fn_1_288F98(char* obj);
void fn_1_28A12C(char* vec, char* pos, unsigned int n, const void* value);
void fn_1_28A018(char* vec, char* first, char* last);

void fn_1_288DF0(char* vec, unsigned int n);
void fn_1_288E64(char* vec, unsigned int n);
}

// Filler record of the 8-byte vector: zero key, value from rodata 1AD48.
struct Fill8 {
    unsigned int key;
    float val;
};

void fn_1_288DF0(char* vec, unsigned int n) {
    unsigned int count = *(unsigned int*)(vec + 4);
    if (n > count) {
        Fill8 fill = { 0, *(float*)lbl_1_rodata_1AD48 };
        fn_1_289C4C(vec, *(char**)(vec + 8) + count * 8, n - count, &fill);
    } else if (n < count) {
        fn_1_289AFC(vec, *(char**)(vec + 8) + n * 8, *(char**)(vec + 8) + count * 8);
    }
}

void fn_1_288E64(char* vec, unsigned int n) {
    unsigned int count = *(unsigned int*)(vec + 4);
    if (n > count) {
        char tmp[0x10];
        fn_1_288F98(tmp);
        fn_1_28A12C(vec, *(char**)(vec + 8) + count * 0x10, n - count, tmp);
        // tmp.ptr (+0xC) is owned by the temporary; the copies took their own.
        char* owned = *(char**)(tmp + 0xC);
        if (owned != 0)
            fn_1_236D24(owned);
    } else if (n < count) {
        fn_1_28A018(vec, *(char**)(vec + 8) + n * 0x10, *(char**)(vec + 8) + count * 0x10);
    }
}
