// REL unit .text 0x274794..0x275578 (Havok physics): three functions, 3652 B.
//
//  fn_1_274794 (388 B): vector<8-byte element>::reserve(n). n <= cap (+0)
//    returns; n > 0x1FFFFFFF throws length_error; otherwise the live elements
//    (count +4, begin +8) are copied into a new block of n elements, the new
//    block is swapped in and the old one is destroyed through fn_1_38298(tmp, -1).
//  fn_1_274918 (392 B): vector<0x80-byte element>::erase(pos): the tail after
//    pos moves down one element (the body is copied without its vtable word),
//    count -1, then the removed last slot's virtual slot +8 runs with flag -1;
//    pos is returned.
//  fn_1_274AA0 (2776 B): vector<0x80-byte element>::insert(pos, n, value) with
//    the same length_error check as reserve, growth by doubling (capped at
//    0x1FFFFFF) and an in-place path when the tail fits.
//
// Offsets, calls and arguments from the retail disassembly. Local names are
// placeholders; only offsets, calls and the data labels are verified.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
extern char lbl_1_data_35578;
extern char lbl_1_data_35568;
extern char lbl_1_data_35558;
extern char lbl_1_data_3CF0;
extern char lbl_1_data_3D14;
extern char lbl_1_rodata_1AAA0;
extern char lbl_1_rodata_1AA38;
extern char lbl_1_rodata_1AA70;
extern unsigned long strlen(const char*);
extern char* strcpy(char*, const char*);
extern void* fn_80006D70(u32 size);
extern void fn_1_258AA8(char** str, void* buf);
extern void fn_1_2588C4(void*);
extern void fn_800081C4(char* msg, void* guard, void (*dtor)(void*));
extern void* fn_1_236CD0(u32 size, int align);
extern void fn_1_38238(void* vec, s32 flag);
extern void fn_1_38298(void* vec, s32 flag);
}

// vector<8-byte element>: cap +0, count +4, begin +8.
struct Elem8 {
    u32 w00;  // 0x00
    u32 w04;  // 0x04
};

struct Vec8 {
    u32 cap;      // 0x00
    u32 count;    // 0x04
    Elem8* data;  // 0x08
};

// vector<0x80-byte element>: cap +0, size +4, begin +8.
struct Elem80 {
    void* vt;        // 0x00
    u32 w04;         // 0x04
    u32 w08;         // 0x08
    u32 w0C;         // 0x0C
    f32 f10[16];     // 0x10..0x4C
    u8 b50;          // 0x50
    f32 f54[5];      // 0x54..0x64
    u32 w68;         // 0x68
    u32 w6C;         // 0x6C
    u32 w70;         // 0x70
    u8 pad[0x0C];    // 0x74..0x7F
};

struct Vec80 {
    u32 cap;       // 0x00
    u32 size;      // 0x04
    Elem80* begin; // 0x08
};

struct LenGuard {
    void* vt;   // 0x00
    char* str;  // 0x04
};

typedef void (*VFn)(void*, s32);

// Element copies. assign skips the vtable word and the pad, as retail does;
// construct also writes the two vtable stores before the body.
static void assign_body80(Elem80* d, const Elem80* s) {
    d->w04 = s->w04;
    d->w08 = s->w08;
    d->w0C = s->w0C;
    for (s32 i = 0; i < 16; i++) {
        d->f10[i] = s->f10[i];
    }
    d->b50 = s->b50;
    for (s32 i = 0; i < 5; i++) {
        d->f54[i] = s->f54[i];
    }
    d->w68 = s->w68;
    d->w6C = s->w6C;
    d->w70 = s->w70;
}

static void construct80(Elem80* d, const Elem80* s) {
    d->vt = &lbl_1_data_3CF0;
    assign_body80(d, s);
    d->vt = &lbl_1_data_3D14;
}

static void throw_length(char* msg, char* fin) {
    LenGuard g;
    g.vt = &lbl_1_data_35578;
    g.vt = &lbl_1_data_35568;
    u32 len = (u32)strlen(msg) + 1;
    char* buf = (char*)fn_80006D70(len);
    fn_1_258AA8(&g.str, buf);
    strcpy(g.str, msg);
    g.vt = &lbl_1_data_35558;
    fn_800081C4(fin, &g, fn_1_2588C4);
}

extern "C" void fn_1_274794(Vec8* self, u32 n) {
    Vec8 tmp;

    if (n <= self->cap) {
        return;
    }
    if (n > 0x1FFFFFFF) {
        throw_length(&lbl_1_rodata_1AAA0, &lbl_1_rodata_1AA38);
    }

    tmp.cap = 0;
    tmp.count = 0;
    tmp.data = 0;
    tmp.data = (Elem8*)fn_1_236CD0(n * 8, 0xE);
    tmp.cap = n;

    Elem8* src = self->data;
    Elem8* end = self->data + self->count;
    Elem8* dst = tmp.data;
    while (src < end) {
        if (dst != 0) {
            dst->w00 = src->w00;
            dst->w04 = src->w04;
        }
        dst++;
        src++;
        tmp.count++;
    }

    u32 c = self->cap;
    u32 k = self->count;
    Elem8* b = self->data;
    self->cap = tmp.cap;
    self->count = tmp.count;
    self->data = tmp.data;
    tmp.cap = c;
    tmp.count = k;
    tmp.data = b;
    fn_1_38298(&tmp, -1);
}

extern "C" void* fn_1_274918(Vec80* self, Elem80* pos) {
    Elem80* end = self->begin + self->size;
    s32 after = end - pos;  // elements from pos to end, including pos
    if (after != 1) {
        Elem80* src = pos + 1;
        if (src < end) {
            Elem80* dst = pos;
            for (s32 i = 0; i < after - 1; i++) {
                assign_body80(dst, src);
                dst++;
                src++;
            }
        }
    }
    self->size--;
    Elem80* last = self->begin + self->size;
    VFn* vt = *(VFn**)last;
    vt[2](last, -1);
    return pos;
}

extern "C" void fn_1_274AA0(Vec80* self, Elem80* pos, u32 n, Elem80* value) {
    Vec80 tmp;

    if (n == 0) {
        return;
    }
    if (n > 0x1FFFFFF || self->size > 0x1FFFFFF - n) {
        throw_length(&lbl_1_rodata_1AA70, &lbl_1_rodata_1AA38);
    }

    u32 size = self->size;
    if (size + n > self->cap) {
        tmp.cap = 0;
        tmp.size = 0;
        tmp.begin = 0;
        u32 newcap = self->cap != 0 ? self->cap : 1;
        while (size + n > newcap) {
            if (newcap < 0xFFFFF) {
                newcap *= 2;
            } else {
                newcap = 0x1FFFFFF;
            }
        }
        tmp.begin = (Elem80*)fn_1_236CD0(newcap * 0x80, 0xE);
        tmp.cap = newcap;

        Elem80* src = self->begin;
        Elem80* end = self->begin + size;
        Elem80* dst = tmp.begin;
        while (src < pos) {
            if (dst != 0) {
                construct80(dst, src);
            }
            dst++;
            src++;
            tmp.size++;
        }
        for (u32 left = n; left != 0; left--) {
            if (dst != 0) {
                construct80(dst, value);
            }
            dst++;
            tmp.size++;
        }
        while (src < end) {
            if (dst != 0) {
                construct80(dst, src);
            }
            dst++;
            src++;
            tmp.size++;
        }

        u32 c = self->cap;
        u32 s = self->size;
        Elem80* b = self->begin;
        self->cap = tmp.cap;
        self->size = tmp.size;
        self->begin = tmp.begin;
        tmp.cap = c;
        tmp.size = s;
        tmp.begin = b;
        fn_1_38238(&tmp, -1);
        return;
    }

    Elem80* end = self->begin + size;
    s32 after = end - pos;
    if ((s32)n > after) {
        // The tail moves up by n; the first n - after new slots are copies of value.
        Elem80* dst = end;
        for (u32 left = n; left > (u32)after; left--) {
            construct80(dst, value);
            dst++;
            self->size++;
        }
        Elem80* src = pos;
        while (src < end) {
            construct80(dst, src);
            dst++;
            src++;
            self->size++;
        }
        for (u32 j = 0; j < n; j++) {
            assign_body80(pos + j, value);
        }
    } else {
        // The last n elements are appended, the middle shifts up, value fills the gap.
        Elem80* src = end - n;
        Elem80* dst = end;
        while (src < end) {
            construct80(dst, src);
            dst++;
            src++;
            self->size++;
        }
        s32 k = after - (s32)n;
        Elem80* mid = pos + n;
        if (!(mid > value) && value < end) {
            value += n;
        }
        Elem80* sp = pos + k;
        Elem80* dp = end;
        while (sp > pos) {
            sp--;
            dp--;
            assign_body80(dp, sp);
        }
        for (u32 j = 0; j < n; j++) {
            assign_body80(pos + j, value);
        }
    }
}
