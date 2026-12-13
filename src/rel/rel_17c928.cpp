// REL unit .text 0x17C928..0x17CBF0:
//   fn_1_17C928 instantiate: creates a 0x34-byte object, installs the
//     vtable chain lbl_1_data_1E2F8 -> lbl_80219D14 -> lbl_80218990 ->
//     lbl_1_data_200C8 in steps while clearing the deep-string member at
//     +8, holders at +0xC/+0x10/+0x1C/+0x20/+0x2C/+0x30 and the deep
//     string at +0x24, reads one word at a meta-driven offset, then
//     destroys the object through fn_1_17C9DC(obj, 1, ctx).
//   fn_1_17C9DC destructor: walks the vtable chain back down releasing
//     each level's members in reverse order (holders and deep strings),
//     frees the object through __dl__8igObjectFPv when its short flag
//     argument is positive, and returns this.
//
// EQUIVALENT: same size and calls; GC/2.7 keeps deep-string pointers in
// r4 where retail uses r3 in the release sequences (the StrDeep fold
// class, cf. rel_1db530).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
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
    StrDeep m24;        // 0x24
    u8 pad28[4];        // 0x28
    Holder m2C;         // 0x2C
    Holder m30;         // 0x30
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_200C8[];
extern void* lbl_802329D0;

extern "C" Obj* fn_1_17C9DC(Obj* obj, short flag, void* ctx);

extern "C" void* fn_1_17C928() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vt = lbl_1_data_1E2F8;
        obj->m08.p = 0;
        obj->vt = lbl_80219D14;
        obj->m0C.ptr = 0;
        obj->m10.ptr = 0;
        obj->vt = lbl_80218990;
        obj->m1C.ptr = 0;
        obj->vt = lbl_1_data_200C8;
        obj->m20.ptr = 0;
        obj->m24.p = 0;
        obj->m2C.ptr = 0;
        obj->m30.ptr = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_17C9DC(obj, 1, lbl_802329D0);
    return result;
}

extern "C" Obj* fn_1_17C9DC(Obj* obj, short flag, void* ctx) {
    (void)ctx;
    if (obj != 0) {
        obj->vt = lbl_1_data_200C8;
        if (&obj->m30 != 0) {
            obj->m30.release();
        }
        if (&obj->m2C != 0) {
            obj->m2C.release();
        }
        if (&obj->m24 != 0) {
            obj->m24.release();
        }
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
        if (flag > 0) {
            __dl__8igObjectFPv(obj);
        }
    }
    return obj;
}

