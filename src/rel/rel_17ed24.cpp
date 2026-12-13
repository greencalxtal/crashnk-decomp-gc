// REL unit .text 0x17ED24..0x17EF10 (fn_1_17ED24): instantiate shape.
// Creates a 0x24-byte object, installs the vtable chain
// lbl_1_data_1E2F8 -> lbl_80219D14 -> lbl_80218990 -> lbl_1_data_1F84C
// in steps while clearing a deep-string member at +8 and holders at
// +0xC/+0x10/+0x1C/+0x20, reads one word at a meta-driven offset, then
// walks the chain back down releasing each level's members and destroys
// the object. Same shape as rel_17b248.cpp (manual style of
// rel_1871d0.cpp).
//
// EQUIVALENT: same size and instruction sequence; GC/2.7 keeps the
// deep-string pointer in r4 where retail uses r3 in the release
// sequence (the StrDeep fold class, cf. rel_1db530).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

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

struct Obj {
    void** vt;          // 0x00
    u32 pad04;          // 0x04
    StrDeep m08;        // 0x08
    Holder m0C;         // 0x0C
    Holder m10;         // 0x10
    u8 pad14[8];        // 0x14
    Holder m1C;         // 0x1C
    Holder m20;         // 0x20
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_1F84C[];
extern void* lbl_802329D0;

extern "C" void* fn_1_17ED24() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_1_data_1E2F8;
        obj->m08.p = 0;
        obj->vt = lbl_80219D14;
        obj->m0C.ptr = 0;
        obj->m10.ptr = 0;
        obj->vt = lbl_80218990;
        obj->m1C.ptr = 0;
        obj->vt = lbl_1_data_1F84C;
        obj->m20.ptr = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vt = lbl_1_data_1F84C;
        if (&obj->m20 != 0) {
            obj->m20.release();
        }
        if (obj != 0) {
            obj->vt = lbl_80218990;
            if (&obj->m1C != 0) {
                obj->m1C.release();
            }
            if (obj != 0) {
                obj->vt = lbl_80219D14;
                if (&obj->m10 != 0) {
                    obj->m10.release();
                }
                if (&obj->m0C != 0) {
                    obj->m0C.release();
                }
                if (obj != 0) {
                    obj->vt = lbl_1_data_1E2F8;
                    if (&obj->m08 != 0) {
                        obj->m08.release();
                    }
                }
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
