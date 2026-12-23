// Registers one child object in *arg0 (ref-count shuffle around fn_80057240).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

// REL unit .text 0x192500..0x19264C (carved from auto/tu_192500): same skeleton as the other
// meta-table registrations (state flags, fn_80057240 with a 13-argument list,
// then the ref-count shuffle on the result).

extern "C" {
extern char lbl_1_bss_49DC8[];
void fn_1_1887C8(void);
void fn_1_192458(void);
void fn_1_19264C(void);
void fn_1_1926A0(void);
void igDataList_getMetaObject(void);
extern char lbl_1_data_20CBC[];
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

extern "C" void fn_1_192500(void** arg0) {
    init_state(lbl_1_bss_49DC8);
    void* obj;
    fn_80057240(&obj, 0, lbl_1_bss_49DC8 + 0x410, (void*)igDataList_getMetaObject, (void*)fn_1_1887C8,
                (void*)fn_1_19264C, lbl_1_data_20CBC, 0x14,
                (void*)fn_1_192458,
                0,
                (void*)fn_1_1926A0,
                0,
                0);
    void* keep = obj;
    ref_add(obj);
    ref_release(obj);
    *arg0 = keep;
    ref_add(*arg0);
    ref_release(keep);
}
