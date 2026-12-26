// REL unit .text 0x1B9A90..0x1B9D24: history stack helpers over the
// list at lbl_1_bss_4DA90 (8-byte entries {id, value} at +4, capacity
// at +0, top index at +0x10).
//   fn_1_1B9A90(item, id, flag): forwards to fn_1_1B9AE4 with the
//     global list (the 5th argument repeats item and is unused).
//   fn_1_1B9ACC(): top = -1 (reset).
//   fn_1_1B9AE4(list, item, id, flag, unused): scans entries
//     top..0 for id; on a hit pops it (top -= hits) and returns 1.
//     Otherwise returns 1 without pushing when flag is set or
//     item->id == id; else pushes {item->id, item->value} when
//     -1 <= top < capacity-1 and returns 1, else 0.
//   fn_1_1B9BBC(out): out = {-1-word pattern 0/-1} then the top entry
//     when in range.
//   fn_1_1B9C18(arg0): scans from the top while entries match
//     arg0->value, remembering the last id different from arg0->id;
//     returns it (0 when the stack is empty).
//   fn_1_1B9CA8(arg0): calls fn_1_1C0194 on the addref'd ref at
//     arg0+4 and returns its result.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls/stores;
// register allocation/scheduling differs (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_800590E4(void* p);
s32 fn_1_1C0194(void* a, const char* b);
}

struct Entry {
    u32 id;   // 0x00
    s32 val;  // 0x04
};

struct List {
    s32 capacity;  // 0x00
    Entry* array;  // 0x04
    u8 pad8[8];
    s32 top;       // 0x10
};

extern "C" {
extern List* lbl_1_bss_4DA90;
}

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

extern "C" s32 fn_1_1B9AE4(List* list, Entry* item, u32 id, u8 flag, void* unused);

extern "C" s32 fn_1_1B9A90(Entry* arg0, u32 arg1, u8 arg2) {
    return fn_1_1B9AE4(lbl_1_bss_4DA90, arg0, arg1, arg2, arg0);
}

extern "C" void fn_1_1B9ACC() {
    lbl_1_bss_4DA90->top = -1;
}

#pragma dont_inline on
extern "C" s32 fn_1_1B9AE4(List* list, Entry* item, u32 id, u8 flag, void* unused) {
    (void)unused;
    s32 top = list->top;
    s32 result = 0;
    for (s32 k = 0; k < top + 1; k++) {
        u32 v = 0;
        if ((k <= top) && (top < list->capacity)) {
            v = list->array[top - k].id;
        }
        if (v == id) {
            list->top = list->top - (k + 1);
            return 1;
        }
    }
    if ((flag != 0) || (item->id == id)) {
        return 1;
    }
    if ((top >= -1) && (top < list->capacity - 1)) {
        result = 1;
        list->top = list->top + 1;
        list->array[list->top].id = item->id;
        list->array[list->top].val = item->val;
    }
    return result;
}
#pragma dont_inline reset

extern "C" void fn_1_1B9BBC(Entry* arg0) {
    arg0->val = -1;
    arg0->id = 0;
    s32 top = lbl_1_bss_4DA90->top;
    if (((top + 1) != 0) && (top >= 0) && (top < lbl_1_bss_4DA90->capacity)) {
        Entry* e = &lbl_1_bss_4DA90->array[top];
        arg0->id = e->id;
        arg0->val = e->val;
    }
}

extern "C" s32 fn_1_1B9C18(Entry* arg0) {
    u32 result = 0;
    s32 top = lbl_1_bss_4DA90->top;
    if ((top + 1) == 0) {
        return 0;
    }
    s32 val = -1;
    u32 curId = 0;
    for (s32 k = 0; k < top + 1; k++) {
        if ((k <= top) && (top < lbl_1_bss_4DA90->capacity)) {
            curId = lbl_1_bss_4DA90->array[top - k].id;
            val = lbl_1_bss_4DA90->array[top - k].val;
        }
        if (val != arg0->val) {
            break;
        }
        if (curId != arg0->id) {
            result = curId;
        }
    }
    return (s32)result;
}

struct RefHolder {
    u8 pad0[4];
    RefObj* f4;  // 0x04
};

extern "C" s32 fn_1_1B9CA8(RefHolder* arg0, const char* name) {
    RefObj* ref = arg0->f4;
    if (ref != 0) {
        ref->refs = ref->refs + 1;
    }
    s32 result = fn_1_1C0194(ref, name);
    if (ref != 0) {
        ref->refs = ref->refs - 1;
        if ((ref->refs & 0x7FFFFF) == 0) {
            fn_800590E4(ref);
        }
    }
    return result;
}
