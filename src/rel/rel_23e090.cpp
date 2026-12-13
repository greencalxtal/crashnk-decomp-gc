// REL unit .text 0x23E090..0x23E1B4: fn_1_23E090 calls
// fn_801DEF8C(*lbl_1_bss_65944) then slot 0x28 of the
// singleton object; fn_1_23E0E0 polls slot 0x20 (slot 0x1C
// once if nonzero), pumping arg0 through the +0x18 function
// pointer at *(arg0+4) while the state is neither 0 nor 4.
// The singleton is passed by value per the retail registers.

typedef signed int s32;

extern void** lbl_1_bss_65944;

extern "C" {
s32 fn_1_23E090();
s32 fn_1_23E0E0(void* arg0);
void fn_801DEF8C(void* arg);
}

static inline void* singleObj() {
    return *(void**)*lbl_1_bss_65944;
}
static inline s32 singletonState() {
    void* obj = singleObj();
    return ((s32 (**)(void*, void*))*(void**)obj)[0x20 / 4](
        *lbl_1_bss_65944, obj);
}

extern "C" s32 fn_1_23E090() {
    fn_801DEF8C(*lbl_1_bss_65944);
    void* temp = singleObj();
    ((void (**)(void*, int, void*))*(void**)temp)[0x28 / 4](
        *lbl_1_bss_65944, 1, temp);
    return 1;
}

extern "C" s32 fn_1_23E0E0(void* arg0_) {
    char* arg0 = (char*)arg0_;
    s32 state = singletonState();
    if (state != 0) {
        void* obj = singleObj();
        ((void (**)(void*, void*))*(void**)obj)[0x1C / 4](
            *lbl_1_bss_65944, obj);
    }
    state = singletonState();
    while (state != 0 && state != 4) {
        ((void (**)(void*))((char*)*(void**)(arg0 + 4)))[0x18 / 4](arg0_);
        state = singletonState();
    }
    return 1;
}
