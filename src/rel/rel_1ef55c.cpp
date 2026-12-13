// REL unit .text 0x1EF55C..0x1EF6A8 (fn_1_1EF55C): drain loop over
// the object at +0x18 and the four slots at +0x1C..+0x28 (while slot
// 0x50 reports a positive count, take the slot-0x54 result, filter
// it through fn_8005A5AC and pass it with the object to
// fn_8011318C, reloading the slot object each round), then set the
// +0x14 byte. Same shape as rel_1eebf4. Verified against the retail
// disassembly. Type and member names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef signed long s32;

struct VtEB {
    u8 pad000[0x50];
    s32 (*slot50)(void* self);                // +0x50
    void* (*slot54)(void* self, s32 a);        // +0x54 (returns the item in r3)
};

struct Self55 {
    u8 pad00[0x14];
    u8 byte14;        // +0x14
    u8 pad15[0x18 - 0x15];
    void* f18;        // +0x18
    void* slots[4];   // +0x1C..+0x28
};

extern "C" {
unsigned char fn_8005A5AC(void* object, void* meta);
void fn_8011318C(void* a, void* b);
extern void* lbl_802408D8;
}

static inline void drainSlot(void* obj) {
    if (obj == 0)
        return;
    for (;;) {
        if (((VtEB*)*(void***)obj)->slot50(obj) <= 0)
            break;
        void* var = ((VtEB*)*(void***)obj)->slot54(obj, 0);
        void* filtered = 0;
        if (var && fn_8005A5AC(var, lbl_802408D8) != 0)
            filtered = var;
        fn_8011318C(filtered, obj);
    }
}

extern "C" void fn_1_1EF55C(Self55* arg0) {
    void* obj = arg0->f18;
    if (obj != 0) {
        for (;;) {
            if (((VtEB*)*(void***)obj)->slot50(obj) <= 0)
                break;
            void* var = ((VtEB*)*(void***)obj)->slot54(obj, 0);
            void* filtered = 0;
            if (var && fn_8005A5AC(var, lbl_802408D8) != 0)
                filtered = var;
            fn_8011318C(filtered, obj);
            obj = arg0->f18;
        }
    }
    for (int i = 0; i < 4; i++) {
        void* slotObj = arg0->slots[i];
        if (slotObj != 0) {
            for (;;) {
                if (((VtEB*)*(void***)slotObj)->slot50(slotObj) <= 0)
                    break;
                void* var = ((VtEB*)*(void***)slotObj)->slot54(slotObj, 0);
                void* filtered = 0;
                if (var && fn_8005A5AC(var, lbl_802408D8) != 0)
                    filtered = var;
                fn_8011318C(filtered, slotObj);
                slotObj = arg0->slots[i];
            }
        }
    }
    arg0->byte14 = 1;
}
