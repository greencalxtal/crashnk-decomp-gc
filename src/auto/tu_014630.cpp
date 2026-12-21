// REL unit .text 0x14630..0x1479C (inside auto/tu_014630): reconciles the
// object's state byte (+8) with the track manager and dispatches it.
//
// When the manager at lbl_1_bss_12C5C is up, the entry returned by
// fn_1_4ED10(manager, self+0x34) carries a flag word at +0x10; with bit 2 set
// and either its sub-object's byte +0x20 clear or the global at
// lbl_1_bss_28B0 in mode 7, the state is forced to 2. State 2 goes to
// fn_1_1BE50(self+0x14, self+0xC, a, b), states 0..9 (except 2) call virtual
// slot 0xC of self->entries[state] with (a, b). Slot 0x18 refreshes the byte
// at +0x38; a refresh to zero releases the entry through fn_1_13B38.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

// Polymorphic receiver: vtable pointer at +4 (4-byte non-virtual base first),
// call passes the complete object.
struct EntryHead {
    int field0;  // 0x00
};

struct Entry : EntryHead {
    virtual void v08();
    virtual void v0C(void* a, void* b);
    virtual void v10();
    virtual void v14();
    virtual u8 v18();
};

struct Sub {
    u8 pad0[8];
    void* f8;   // 0x08
    u8 padC[4];
    u32 f10;    // 0x10
};

struct Global {
    u8 pad0[0x24C];
    s32 f24C;  // 0x24C
};

struct Self {
    u8 pad0[8];
    s32 state;         // 0x08
    Entry* entries[1];  // 0x0C
    u8 pad10[4];
    void* f14;         // 0x14
    u8 pad18[0x1C];
    s32 f34;           // 0x34
    u8 b38;            // 0x38
};

extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_4AD4;
extern "C" void* fn_1_4ED10(void* mgr, int index);
extern "C" void fn_1_1BE50(void* obj, void* array, void* a, void* b);
extern "C" void fn_1_13B38(void* mgr, int id);

extern "C" void fn_1_14630(Self* self, void* a4, void* a5) {
    s32 state = self->state;
    if (lbl_1_bss_12C5C != 0) {
        Sub* sub = (Sub*)fn_1_4ED10(lbl_1_bss_12C5C, self->f34);
        if (sub != 0 && (sub->f10 & 4) != 0) {
            u8* obj = (u8*)sub->f8;
            if (obj[0x20] == 0 || ((Global*)lbl_1_bss_28B0)->f24C == 7) {
                state = 2;
            }
        }
    }
    switch (state) {
    case -1:
    case 10:
        break;
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        self->entries[state]->v0C(a4, a5);
        break;
    case 2:
        fn_1_1BE50(self->f14, &self->entries[0], a4, a5);
        break;
    }
    if (self->b38 != 0) {
        self->b38 = self->entries[state]->v18();
        if (self->b38 == 0) {
            fn_1_13B38(lbl_1_bss_4AD4, self->f34);
        }
    } else {
        self->b38 = self->entries[state]->v18();
    }
}
