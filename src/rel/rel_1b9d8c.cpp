// REL unit .text 0x1B9D8C..0x1B9EE0 + 0x1B9EE0..0x1BA00C:
//   fn_1_1B9D8C(arg0): reads a count from the cursor at arg0+0xC;
//     when positive creates the 0x14-byte list object (vtable chain
//     254B8/254A8/25498 at +8, count at +0, kind 1 at +0xC selecting
//     the fn_1_1B8D58(count*0x10) array, zero at +0x10) into
//     lbl_1_bss_4DB08, then per entry copies 0x10 bytes from the
//     cursor and calls vtable slot 3 (+0xC) of the list with
//     (list, &buf). Returns 1.
//   fn_1_1B9EE0(arg0, arg1): append-if-absent on a 0x10-byte element
//     array copying all 16 bytes (same shape as fn_1_1A625C).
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
extern char lbl_1_data_25498[];
extern char lbl_1_data_254A8[];
extern char lbl_1_data_254B8[];
void* fn_1_1B8D58(s32 size);
void* fn_1_1B8D78(s32 size);
void* fn_1_1B8E40(s32 size);
void* memcpy(void* dst, const void* src, int n);
}

struct ListObj {
    s32 f0;     // 0x00
    void* f4;   // 0x04
    void* f8;   // 0x08
    s32 fC;     // 0x0C
    s32 f10;    // 0x10
};

extern "C" {
extern ListObj* lbl_1_bss_4DB08;
}

struct Reader {
    u8 pad0[0xC];
    char* cursor;  // 0x0C
};

static inline s32 read32(Reader* r) {
    s32 v;
    memcpy(&v, r->cursor, 4);
    r->cursor += 4;
    return v;
}

extern "C" s32 fn_1_1B9D8C(Reader* arg0) {
    s32 count = read32(arg0);
    if (count > 0) {
        ListObj* obj = (ListObj*)fn_1_1B8D58(0x14);
        if (obj != 0) {
            obj->f8 = lbl_1_data_254B8;
            obj->f0 = count;
            obj->fC = 1;
            switch (obj->fC) {
            case 0: obj->f4 = fn_1_1B8D78(count * 0x10); break;
            case 1: obj->f4 = fn_1_1B8D58(count * 0x10); break;
            case 2: obj->f4 = fn_1_1B8E40(count * 0x10); break;
            }
            obj->f8 = lbl_1_data_254A8;
            obj->f10 = 0;
            obj->f8 = lbl_1_data_25498;
        }
        lbl_1_bss_4DB08 = obj;
    }
    for (s32 i = 0; i < count; i++) {
        char buf[0x10];
        memcpy(buf, arg0->cursor, 0x10);
        arg0->cursor += 0x10;
        ListObj* list = lbl_1_bss_4DB08;
        void** vt = *(void***)((char*)list + 8);
        ((void (*)(ListObj*, char*))vt[3])(list, buf);
    }
    return 1;
}

struct Item {
    u32 w[4];  // 0x10
};

struct Vt {
    void* slots[3];  // +0x08 is slot 2
};

struct Self {
    s32 f0;     // 0x00 capacity
    u8* f4;     // 0x04 array
    Vt* f8;     // 0x08 vtable
    s32 fC;     // 0x0C
    s32 f10;    // 0x10 count
};

extern "C" s32 fn_1_1B9EE0(Self* self, Item* item) {
    if (item == 0) return 0;
    if (self->f0 <= self->f10) return 0;
    s32 ok = 1;
    for (s32 i = 0; i < self->f10; i++) {
        if (((int (*)(Self*, Item*, void*))self->f8->slots[2])(self, item, self->f4 + i * 0x10) != 0) {
            ok = 0;
            break;
        }
    }
    if (ok == 0) return 0;
    Item* dst = (Item*)(self->f4 + self->f10 * 0x10);
    dst->w[0] = item->w[0];
    dst->w[1] = item->w[1];
    dst->w[2] = item->w[2];
    dst->w[3] = item->w[3];
    self->f10++;
    return 1;
}
