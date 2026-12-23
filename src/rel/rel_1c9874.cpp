// REL unit .text 0x1C9874..0x1C99F4: creates a 0x10-byte tagged holder for an
// entry looked up in the table argument (fn_1_1C9874, 384 B). Carved from
// auto/tu_1c9874.cpp.
//
// The holder gets the tag "GDIC" at +8 and a reference to a sub-entry at +0xC.
// The entry is found with fn_8005BF04 and checked with fn_8005A5AC, then its
// +0x14 word is the sub-entry, checked the same way. Both are reference
// counted (+4, low 23 bits decide the release). The table argument is
// released last. Returns the holder, or 0 when the allocation fails.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef signed long s32;
typedef unsigned char u8;

extern "C" {
extern void* lbl_802336C4;       // meta field slot (pointer variable)
extern void* lbl_802413B0;       // meta for the entry (pointer variable)
extern void* lbl_80240A60;       // meta for the sub-entry (pointer variable)
extern char lbl_1_data_26510[];  // entry name

void* fn_1_8D8C(u32 size);
void* fn_8005BF04(void* table, void* key, char* name);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_800590E4(void* p);
}

#define RC(o) (*(s32*)((char*)(o) + 4))

// Drops one reference; the object is freed when the low 23 bits reach zero.
static void release(void* o) {
    if (o != 0) {
        RC(o) -= 1;
        if ((RC(o) & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

struct Holder {
    u32 _00;     // 0x00
    u32 _04;     // 0x04
    u32 tag;     // 0x08
    void* sub;   // 0x0C
};

extern "C" void* fn_1_1C9874(void* table) {
    void* result = 0;
    Holder* h = (Holder*)fn_1_8D8C(0x10);
    if (h != 0) {
        h->tag = 0x47444943;  // "GDIC"
        h->sub = 0;
        void* first = fn_8005BF04(table, lbl_802336C4, lbl_1_data_26510);
        if (first != 0 && !fn_8005A5AC(first, lbl_802413B0))
            first = 0;
        if (first != 0)
            RC(first) += 1;
        // shortcut: retail reads first+0x14 without a null check, so this only
        // differs where retail would fault (fn_8005BF04 returning 0 after the
        // holder is allocated)
        void* second = first != 0 ? *(void**)((char*)first + 0x14) : 0;
        if (second != 0 && !fn_8005A5AC(second, lbl_80240A60))
            second = 0;
        if (second != 0)
            RC(second) += 1;
        release(h->sub);
        h->sub = second;
        release(first);
        result = h;
    }
    release(table);
    return result;
}
