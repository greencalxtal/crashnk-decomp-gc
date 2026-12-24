// REL unit .text 0x1A13F0..0x1A17D8:
//   fn_1_1A13F0(arg0, arg1): reads a count from the cursor at arg1+0xC;
//     when positive allocates a 0x14-byte list object (fn_1_1B8D58,
//     vtable chain lbl_1_data_24924/24930/24940 at its +8, capacity word
//     at +0, kind 1 at +0xC selecting the array allocation fn_1_1B8D58
//     of count*0x10 at +4, zero at +0x10) and stores it at arg0+8. Then
//     per entry reads a kind word and, by kind, 0xC/4/8 bytes or a
//     fn_1_1B0520 word (kinds 6/7/10/11 also a trailing word) from the
//     cursor, and calls vtable slot 3 of the list at arg0+8 with
//     (list, &kind).
//   fn_1_1A16AC(arg0, arg1): append-if-absent on a 0x10-byte element
//     array (same shape as fn_1_1A625C).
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
extern char lbl_1_data_24924[];
extern char lbl_1_data_24930[];
extern char lbl_1_data_24940[];
void* memcpy(void* dst, const void* src, int n);
void* fn_1_1B8D58(s32 size);
void* fn_1_1B8D78(s32 size);
void* fn_1_1B8E40(s32 size);
void* fn_1_1B0520(void* a);
void fn_1_1BB384(void* a, void* b);
}

struct Reader {
    u8 pad0[0xC];
    char* cursor;  // 0x0C
};

struct ListObj {
    s32 f0;     // 0x00 count
    void* f4;   // 0x04 array
    void* f8;   // 0x08 vtable word
    s32 fC;     // 0x0C kind
    s32 f10;    // 0x10
};

struct Holder {
    u8 pad0[8];
    ListObj* f8;  // 0x08
};

static inline s32 read32(Reader* r) {
    s32 v;
    memcpy(&v, r->cursor, 4);
    r->cursor += 4;
    return v;
}

extern "C" void fn_1_1A13F0(Holder* arg0, Reader* arg1) {
    s32 count = read32(arg1);
    if (count > 0) {
        ListObj* obj = (ListObj*)fn_1_1B8D58(0x14);
        if (obj != 0) {
            obj->f8 = lbl_1_data_24924;
            obj->f0 = count;
            obj->fC = 1;
            switch (obj->fC) {
            case 0: obj->f4 = fn_1_1B8D78(count * 0x10); break;
            case 1: obj->f4 = fn_1_1B8D58(count * 0x10); break;
            case 2: obj->f4 = fn_1_1B8E40(count * 0x10); break;
            }
            obj->f8 = lbl_1_data_24930;
            obj->f10 = 0;
            obj->f8 = lbl_1_data_24940;
        }
        arg0->f8 = obj;
    }
    for (s32 i = 0; i < count; i++) {
        s32 kind = read32(arg1);
        char buf[0x10];
        s32 extra;
        if ((u32)kind <= 0xC) {
            switch (kind) {
            case 0: {
                char* cur = arg1->cursor;
                memcpy(buf, cur, 0xC);
                arg1->cursor += 0xC;
                fn_1_1BB384(buf, cur);
                break;
            }
            case 1:
                memcpy(buf, arg1->cursor, 4);
                arg1->cursor += 4;
                break;
            case 2:
                memcpy(buf, arg1->cursor, 4);
                arg1->cursor += 4;
                break;
            case 3:
                memcpy(buf, arg1->cursor, 8);
                arg1->cursor += 8;
                break;
            case 4:
            case 12:
                *(s32*)buf = (s32)(u32)fn_1_1B0520(arg1);
                break;
            case 5:
                *(s32*)buf = (s32)(u32)fn_1_1B0520(arg1);
                break;
            case 6:
                *(s32*)buf = (s32)(u32)fn_1_1B0520(arg1);
                memcpy(&extra, arg1->cursor, 4);
                arg1->cursor += 4;
                break;
            case 7:
                *(s32*)buf = (s32)(u32)fn_1_1B0520(arg1);
                memcpy(&extra, arg1->cursor, 4);
                arg1->cursor += 4;
                break;
            case 9:
                memcpy(buf, arg1->cursor, 4);
                arg1->cursor += 4;
                break;
            case 10:
            case 11:
                *(s32*)buf = (s32)(u32)fn_1_1B0520(arg1);
                memcpy(&extra, arg1->cursor, 4);
                arg1->cursor += 4;
                break;
            }
        }
        ListObj* list = arg0->f8;
        void** vt = *(void***)((char*)list + 8);
        ((void (*)(ListObj*, s32*))vt[3])(list, &kind);
    }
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

// Retail keeps the flag on the stack and writes it through a pointer (a
// functor); the callback returns a bool (only the low byte is tested).
struct Differs {
    bool* unique;
    Item* item;
    Self* self;

    Differs(bool* u, Item* i, Self* s) : unique(u), item(i), self(s) {}
    inline int operator()(u8* elem) {
        if (((bool (*)(Self*, Item*, void*))self->f8->slots[2])(self, item, elem)) {
            *unique = false;
            return true;
        }
        return false;
    }
};

static inline void forEach(Self* self, Item* item, bool* unique) {
    Differs f(unique, item, self);
    for (s32 i = 0; i < self->f10; i++) {
        if (f(self->f4 + i * 0x10) == 1) break;
    }
}

extern "C" s32 fn_1_1A16AC(Self* self, Item* item) {
    if (item == 0) return 0;
    if (self->f0 > self->f10) {
        bool unique = true;
        forEach(self, item, &unique);
        if (!unique) return 0;
        u32* dst = (u32*)(self->f4 + self->f10 * 0x10);
        dst[0] = item->w[0];
        dst[1] = item->w[1];
        dst[2] = item->w[2];
        dst[3] = item->w[3];
        self->f10++;
    } else {
        return 0;
    }
    return 1;
}
