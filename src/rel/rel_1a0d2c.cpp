// REL unit .text 0x1A0D2C..0x1A0F14 (GUI, front-end screens): two functions.
//
// fn_1_1A0D2C (48 B): strcmp(*a, *b) == 0 (the first argument is unused).
// fn_1_1A0D5C (440 B): look a key up in the table returned by fn_1_1A23AC
// (12-byte records: key +0, value +4, flag byte +8). A zero mode returns the
// key itself. A missing or unflagged key returns the 0x12345678 default.
// Otherwise the value is split with sscanf into four bytes and packed.
//
// EQUIVALENT, not matching: same calls, argument values, offsets and branch
// structure as build/GCNE7D/main_rel/asm/auto/tu_1a0d2c.s. Register allocation
// and the frame layout differ.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
extern const char lbl_1_data_24888[];
int strcmp(const char* a, const char* b);
int sscanf(const char* str, const char* fmt, ...);
}

struct Rec12 {
    u32 key;
    u32 val;
    u8 flag;
};

struct Array {
    u8 pad0[4];
    Rec12* base;
    u8 pad8[8];
    s32 count;
};

extern "C" {
Array* fn_1_1A23AC();
}

// fn_1_1A0D2C (0x1A0D2C, 48 bytes): compare two string references.
extern "C" u32 fn_1_1A0D2C(void* unused, const char** a, const char** b) {
    (void)unused;
    return strcmp(*a, *b) == 0;
}

// fn_1_1A0D5C (0x1A0D5C, 440 bytes). a: mode +0, key +4; out receives the value.
extern "C" void fn_1_1A0D5C(u32* a, u32* out) {
    if (a[0] == 0) {
        *out = a[1];
        return;
    }
    Array* t = fn_1_1A23AC();
    u32 key = a[1];

    // First search: the key's flag byte (the 0x12345678 path when it is 0).
    u8 flag9 = 0;
    for (s32 i = 0; i < t->count; i++) {
        Rec12* r = &t->base[i];
        if (r->key == key) {
            flag9 = r->flag;
            break;
        }
    }
    if (flag9 == 0) {
        *out = 0x12345678;
        return;
    }

    // Second search: the same key's value string (set only if its flag is set;
    // the first search found the same record, so the string is always set).
    u32 str = 0;
    for (s32 i = 0; i < t->count; i++) {
        Rec12* r = &t->base[i];
        if (r->key == key) {
            if (r->flag != 0) {
                str = r->val;
            }
            break;
        }
    }

    u32 v18 = 0;
    u32 v14 = 0;
    u32 v10 = 0;
    u32 vc = 0;
    sscanf((const char*)str, lbl_1_data_24888, &v18, &v14, &v10, &vc);
    *out = (v18 << 24) | (vc << 16) | (v10 << 8) | v14;
}
