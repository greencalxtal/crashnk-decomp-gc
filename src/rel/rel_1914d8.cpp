// REL unit .text 0x1914D8..0x19162C (carved from auto/tu_1914d8): registers one
// child object of a meta-table in *arg0. fn_80057240 makes the object into a
// local, then the ref-counts are shuffled as the retail code does.
// The state block (lbl_1_bss_49DC8) gets its once-flags set first.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_bss_49DC8[];
extern char lbl_1_data_20C1C[];
extern char lbl_1_data_20C24[];
void fn_1_1913F4(void);
void fn_1_191680(void);
void fn_1_19162C(void);
void fn_1_17D784(void);
void fn_80058D54(void);
void fn_80057240(...);
void fn_800590E4(void* p);
}

// Bytes +0x1E9/+0x1EA of the state block: set once, then +0x1E9 is forced nonzero.
static void init_state(char* st) {
    if (st[0x1EA] == 0) {
        st[0x1E9] = 0;
        st[0x1EA] = 1;
    }
    if (st[0x1E9] == 0) {
        st[0x1E9] = 1;
    }
}

// Ref-count at +4 (low 23 bits); the last release frees through fn_800590E4.
static void ref_add(void* obj) {
    if (obj) ((int*)obj)[1] += 1;
}

static void ref_release(void* obj) {
    if (obj) {
        int* rc = (int*)obj + 1;
        *rc -= 1;
        if (!(*rc & 0x7FFFFF)) fn_800590E4(obj);
    }
}

extern "C" void fn_1_1914D8(void** arg0) {
    init_state(lbl_1_bss_49DC8);
    void* obj;
    fn_80057240(&obj, 0, lbl_1_bss_49DC8 + 0x3F0, (void*)fn_80058D54, (void*)fn_1_17D784,
                (void*)fn_1_19162C, lbl_1_data_20C24, 0xC,
                (void*)fn_1_1913F4, 0, (void*)fn_1_191680, 0, lbl_1_data_20C1C);
    void* keep = obj;
    ref_add(obj);
    ref_release(obj);
    *arg0 = keep;
    ref_add(*arg0);
    ref_release(keep);
}
