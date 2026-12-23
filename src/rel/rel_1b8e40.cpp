// REL unit .text 0x1B8E40..0x1B8EB8 (fn_1_1B8E40): bump allocator over
// the arena at lbl_1_bss_4CBF8. Rounds the size up to 16; when
// used+aligned <= 0x1000 and fewer than 8 allocations are recorded it
// appends an {aligned, ptr} record (8-byte entries at +0x500), bumps
// used (+0x504) and count (+0x508) and returns base+used_before;
// otherwise returns null.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct AllocRecord {
    u32 size;  // 0x00
    void* ptr; // 0x04
};

struct Arena {
    u8 pad0[0x4FC];
    u8* base;            // 0x4FC
    AllocRecord* recs;   // 0x500
    s32 used;            // 0x504
    u32 count;           // 0x508
};

extern "C" {
extern Arena lbl_1_bss_4CBF8;
}

extern "C" void* fn_1_1B8E40(s32 arg0) {
    u32 aligned = (arg0 + 0xF) & 0xFFFFFFF0;
    if (((u32)(lbl_1_bss_4CBF8.used + aligned) <= 0x1000U) && ((u32)lbl_1_bss_4CBF8.count < 8U)) {
        void* result = lbl_1_bss_4CBF8.base + lbl_1_bss_4CBF8.used;
        AllocRecord* rec = &lbl_1_bss_4CBF8.recs[lbl_1_bss_4CBF8.count];
        rec->size = aligned;
        rec->ptr = result;
        lbl_1_bss_4CBF8.used = lbl_1_bss_4CBF8.used + aligned;
        lbl_1_bss_4CBF8.count = lbl_1_bss_4CBF8.count + 1;
        return result;
    }
    return 0;
}
