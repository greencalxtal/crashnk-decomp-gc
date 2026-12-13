// REL unit .text 0x187528..0x1875E4 (fn_1_187528): creates a 0x2C-byte
// object through the engine allocator, constructs it, installs the
// vtable, clears the string member at +0x28, reads one word at a
// meta-driven offset, destroys the string member (header at p-8, count
// at p-4; fn_8006BD54 on the last reference) and destroys the object.
// Same instantiate shape as rel_1871d0.cpp with a deep-string member.
//
// EQUIVALENT: same instruction sequence and size; GC/2.7 keeps the string
// pointer in r4 where retail uses r3 in the release sequence (4 words).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" void fn_8006BD54(void* block, void* header);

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
    void* vtable;   // 0x00
    u8 pad04[0x28 - 0x04];
    StrDeep m28;    // 0x28
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern void* lbl_1_data_22E60[];
extern void* lbl_802329D0;

extern "C" void* fn_1_187528() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x2C, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_1_data_22E60;
        obj->m28.p = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vtable = lbl_1_data_22E60;
        if (&obj->m28 != 0) {
            obj->m28.release();
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
