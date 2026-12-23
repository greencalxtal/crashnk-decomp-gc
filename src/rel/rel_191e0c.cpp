// Adds three named children (kinds 0, 4, 0x10) to the list in arg0 (fn_1_191E0C).
// REL unit .text 0x191E0C..0x1920C0 (carved from auto/tu_191e0c).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_20160[];
extern void* lbl_802333A8;
void* fn_8004E1C0(void);
void* fn_80045AE0(void* p);
void* fn_800ADCB4(void* p);
void* fn_800AEF70(void* p);
void* fn_800468DC(void* pool, const char* text);
unsigned int fn_80046988(int size);
void* fn_8004679C(void* memory);
void fn_80054CEC(void* obj, void** name);
void fn_80054E54(void* obj);
void fn_8005B9F8(void* list, void* value);
void fn_8006BD54(void* block, void* chunk);
void fn_800590E4(void* p);
}

// Shared string pool, made on first use.
static void* pool_handle() {
    if (lbl_802333A8 == 0) {
        void* p = (void*)fn_80046988(0x10);
        if (p != 0) p = fn_8004679C(p);
        lbl_802333A8 = p;
    }
    return lbl_802333A8;
}

// Strings carry their count at -4 and a block header at -8; the last release frees the block.
static void release_str(void* s) {
    if (s) {
        char* h = (char*)s - 8;
        int c = *(int*)((char*)s - 4) - 1;
        *(int*)(h + 4) = c;
        if (c == 0) fn_8006BD54(*(void**)h, h);
    }
}

// Ref-count at +4 (low 23 bits); the last release frees through fn_800590E4.
static void ref_release(void* obj) {
    if (obj) {
        int* rc = (int*)obj + 1;
        *rc -= 1;
        if (!(*rc & 0x7FFFFF)) fn_800590E4(obj);
    }
}

// Names obj, sets its kind word at +8, appends it to the list, drops the local ref.
static void add_child(void* list, void* obj, const char* text, int kind) {
    void* name = fn_800468DC(pool_handle(), text);
    fn_80054CEC(obj, &name);
    release_str(name);
    *(int*)((char*)obj + 8) = kind;
    fn_80054E54(obj);
    fn_8005B9F8(list, obj);
    ref_release(obj);
}

// The addic. checks on the data-table addresses are always taken; kept out.
extern "C" void fn_1_191E0C(void* list) {
    void* obj = fn_80045AE0(fn_8004E1C0());
    add_child(list, obj, lbl_1_data_20160 + 0xB20, 0);
    obj = fn_800ADCB4(fn_8004E1C0());
    add_child(list, obj, lbl_1_data_20160 + 0x21C, 4);
    obj = fn_800AEF70(fn_8004E1C0());
    add_child(list, obj, lbl_1_data_20160 + 0x230, 0x10);
}
