// Engine unit .text 0x800906F4..0x80090938: a meta-field registration and an
// object-list update driven by an id (2 functions, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802394B8;
extern void* lbl_802395A8;
extern void* lbl_80239640;
extern char lbl_802010A0[];
int fn_80056B18(void*);
void fn_800566BC(void*, void*, int);
int fn_80056674(void*, int);
void fn_80071A18(int, int);
void fn_80056738(void*, void*, void*, void*, int);
int fn_800B33D4(igS32);
void fn_800B36B8(igS32, int);
igU8 fn_800B3728(igS32);
void fn_800B34FC(igS32, int);
igU8 fn_8005A5AC(void*, void*);
}

// A container of object pointers (count at +8, array at +10).
struct EngineList {
    igU8 _00[0x08];
    igS32 count;    // 0x08
    igU8 _0C[0x04];
    void** items;   // 0x10
};

// Receiver of fn_80090780: an igObject (vtable at 0) with a list at +14 and
// two state words.
struct EngineUpdater {
    void** vtable;    // 0x00
    igU8 _04[0x0C];
    igS32 id10;       // 0x10
    EngineList* list14; // 0x14
    igS32 state18;    // 0x18
};

extern "C" void fn_800906F4() {
    void* meta = lbl_802394B8;
    char* table = lbl_802010A0;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0x14, 1);
    int n = fn_80056674(meta, index);
    fn_80071A18(n, -1);
    fn_80056738(meta, table + 0x20, table + 0x24, table + 0x28, index);
}

extern "C" igU8 fn_80090780(EngineUpdater* self, igS32 arg) {
    int id = fn_800B33D4(arg);
    if (id < 0) {
        self->state18 = 0;
        return 0;
    }
    fn_800B36B8(arg, id);
    EngineList* list = self->list14;
    igU8 flag = 1;
    void** item = list->items;
    void** end = item + list->count;
    while (item < end) {
        if (fn_8005A5AC(*item, lbl_802395A8) != 0 ||
            fn_8005A5AC(*item, lbl_80239640) != 0) {
            flag = 0;
            break;
        }
        ((void (*)(void*, igS32))(*(void***)*item)[0x54 / 4])(*item, arg);
        item++;
    }
    if (fn_800B3728(arg) != 0 && flag != 0) {
        ((void (*)(EngineUpdater*, igS32))self->vtable[0x74 / 4])(self, arg);
        self->id10 = id;
        if (self->state18 == 2) {
            EngineList* list2 = self->list14;
            void** p = list2->items;
            void** end2 = p + list2->count;
            while (p < end2) {
                if (fn_8005A5AC(*p, lbl_802395A8) != 0 ||
                    fn_8005A5AC(*p, lbl_80239640) != 0) {
                    flag = 0;
                    break;
                }
                igObject* inner = *(igObject**)((char*)*p + 0x0C);
                ((void (*)(igObject*))(*(void***)inner)[0x2C / 4])(inner);
                p++;
            }
        }
    } else {
        fn_800B34FC(arg, id);
        self->state18 = 0;
    }
    return flag;
}
