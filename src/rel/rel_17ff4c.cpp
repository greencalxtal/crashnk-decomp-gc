// REL unit .text 0x17FF4C..0x180208:
//   fn_1_17FF4C meta field setup: registers one field from the string
//     table at lbl_1_data_1E678 (+0x914), flags it through
//     fn_8001F2FC, and names it from +0x92C/+0x930/+0x934
//     (fields-init shape, cf. rel_1db8ec).
//   fn_1_17FFD8 instantiate: creates a 0x2C-byte object, installs the
//     vtable chain lbl_1_data_1E2F8 -> lbl_801F7788 -> lbl_1_data_1F564
//     while clearing the deep-string member at +8 and the holders at
//     +0x14..+0x28, reads one word at a meta-driven offset, walks the
//     chain back down releasing each level's members in reverse, and
//     destroys the object.
//
// EQUIVALENT: same size and calls; the deep-string release differs by
// register choice (the StrDeep fold class, cf. rel_1db530), and the
// field setup is fields-init class (base rematerialisation).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_8006BD54(void* block, void* header);

struct RefObj {
    void* vtable;
    u32 refs;
};

// reference-counted pointer: count in the low 23 bits of +4
struct Holder {
    RefObj* ptr;
    void release() {
        RefObj* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                fn_800590E4(o);
            }
        }
    }
};

struct StrDeep {
    char* p;
    void release() {
        if (p != 0) {
            char* h = p - 8;
            u32 n = *(u32*)(p - 4) - 1;
            *(u32*)(h + 4) = n;
            if (n == 0)
                fn_8006BD54(*(void**)h, (void*)h);
        }
    }
};

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void fn_8001F2FC(void* field, s32 n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_49820;
extern char lbl_1_data_1E678[];

void fn_1_17FF4C() {
    void* meta = lbl_1_bss_49820;
    char* base = lbl_1_data_1E678;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x914, 1);
    fn_8001F2FC(fn_80056674(meta, idx), 1);
    fn_80056738(meta, base + 0x92C, base + 0x930, base + 0x934, idx);
}
}

struct Obj {
    void** vt;          // 0x00
    u32 pad04;          // 0x04
    StrDeep m08;        // 0x08
    u8 pad0C[8];        // 0x0C
    Holder m14;         // 0x14
    Holder m18;         // 0x18
    Holder m1C;         // 0x1C
    Holder m20;         // 0x20
    Holder m24;         // 0x24
    Holder m28;         // 0x28
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern void* lbl_1_data_1E2F8[];
extern void* lbl_801F7788[];
extern void* lbl_1_data_1F564[];
extern void* lbl_802329D0;

extern "C" void* fn_1_17FFD8() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x2C, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_1_data_1E2F8;
        obj->m08.p = 0;
        obj->vt = lbl_801F7788;
        obj->vt = lbl_1_data_1F564;
        obj->m14.ptr = 0;
        obj->m18.ptr = 0;
        obj->m1C.ptr = 0;
        obj->m20.ptr = 0;
        obj->m24.ptr = 0;
        obj->m28.ptr = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vt = lbl_1_data_1F564;
        if (&obj->m28 != 0) {
            obj->m28.release();
        }
        if (&obj->m24 != 0) {
            obj->m24.release();
        }
        if (&obj->m20 != 0) {
            obj->m20.release();
        }
        if (&obj->m1C != 0) {
            obj->m1C.release();
        }
        if (&obj->m18 != 0) {
            obj->m18.release();
        }
        if (&obj->m14 != 0) {
            obj->m14.release();
        }
        if (obj != 0) {
            obj->vt = lbl_801F7788;
            if (obj != 0) {
                obj->vt = lbl_1_data_1E2F8;
                if (&obj->m08 != 0) {
                    obj->m08.release();
                }
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
