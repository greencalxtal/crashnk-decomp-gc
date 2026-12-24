// main_rel .text 0x4B37C-0x4BC60 (auto unit tu_04b37c)
// Message table: fn_1_1A23AC() returns the table, table+4 the entry array, table+0x10 the
// entry count. An entry is 12 bytes: key word, value word, enabled byte.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

#define NULL 0

extern "C" u8 lbl_1_data_A0B8[];
extern "C" char lbl_1_data_A174[];
extern "C" char lbl_1_data_A17C[];
extern "C" char lbl_1_data_A188[];
extern "C" char lbl_1_data_A18C[];

extern "C" void* fn_1_1A23AC(void);
extern "C" void* fn_1_1A2B38(char* name);
extern "C" s32 fn_1_1BB3CC(void* table, char* key);
extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" s32 fn_1_4C084(void* s);
extern "C" s32 fn_8003D81C(s32 a, s32 b);
extern "C" s32 sscanf(const char* str, const char* fmt, ...);

// Enabled entry with this key: value through *val, returns 1; disabled or absent returns 0.
static s32 find_entry(u8* table, s32 key, void** val) {
    u8* ent = *(u8**)(table + 4);
    s32 count = *(s32*)(table + 0x10);
    s32 i;

    for (i = 0; i < count; i++, ent += 0xC) {
        if (*(s32*)ent == key) {
            if (ent[8] == 0) {
                return 0;
            }
            *val = *(void**)(ent + 4);
            return 1;
        }
    }
    return 0;
}

// Sets value and enables the entry with this key; returns 1 when found.
static s32 set_entry(u8* table, s32 key, void* value) {
    u8* ent = *(u8**)(table + 4);
    s32 count = *(s32*)(table + 0x10);
    s32 i;

    for (i = 0; i < count; i++, ent += 0xC) {
        if (*(s32*)ent == key) {
            *(void**)(ent + 4) = value;
            ent[8] = 1;
            return 1;
        }
    }
    return 0;
}

// 0x4B37C: integer value of an enabled entry (sscanf with the format at A174).
extern "C" s32 fn_1_4B37C(char* msg, u8* out) {
    u8* table = (u8*)fn_1_1A23AC();
    s32 key = fn_1_1BB3CC(table, msg);
    void* val = NULL;
    s32 v = 0;

    if (find_entry(table, key, &val)) {
        if (out != NULL) {
            *out = 1;
        }
        sscanf((const char*)val, lbl_1_data_A174, &v);
        return v;
    }
    if (out != NULL) {
        *out = 0;
    }
    return 0;
}

// 0x4B4AC: string value of an enabled entry; NULL when disabled or absent.
extern "C" void* fn_1_4B4AC(char* msg, u8* out) {
    u8* table = (u8*)fn_1_1A23AC();
    s32 key = fn_1_1BB3CC(table, msg);
    void* val = NULL;

    if (find_entry(table, key, &val)) {
        if (out != NULL) {
            *out = 1;
        }
        return val;
    }
    if (out != NULL) {
        *out = 0;
    }
    return NULL;
}

// 0x4B5BC: enabled entry whose value matches one of the three strings at A0B8+0xC0/C4/CC
// (compare results are inverted: returns 1 when the value is in the first two, or the
// third is not equal).
extern "C" s32 fn_1_4B5BC(char* msg, u8* out) {
    u8* table = (u8*)fn_1_1A23AC();
    s32 key = fn_1_1BB3CC(table, msg);
    void* val = NULL;

    if (find_entry(table, key, &val)) {
        if (out != NULL) {
            *out = 1;
        }
        if (fn_8003D81C((s32)val, fn_1_4C084(lbl_1_data_A0B8 + 0xC0)) == 0) {
            return 1;
        }
        if (fn_8003D81C((s32)val, fn_1_4C084(lbl_1_data_A0B8 + 0xC4)) == 0) {
            return 1;
        }
        if (fn_8003D81C((s32)val, fn_1_4C084(lbl_1_data_A0B8 + 0xCC)) == 0) {
            return 1;
        }
        return 0;
    }
    if (out != NULL) {
        *out = 0;
    }
    return 0;
}

// 0x4B730: sets the value of the entry for msg; returns 1 when found.
extern "C" s32 fn_1_4B730(char* msg, void* value) {
    u8* table = (u8*)fn_1_1A23AC();
    s32 key = fn_1_1BB3CC(table, msg);

    if (key < 0) {
        return 0;
    }
    return set_entry(table, key, value);
}

// 0x4B8D4: formats arg with the format at A188 into a 16-byte buffer, then sets the entry
// for msg to the value fn_1_1A2B38 gives for that buffer.
extern "C" s32 fn_1_4B8D4(char* msg, s32 arg) {
    u8* table = (u8*)fn_1_1A23AC();
    s32 key = fn_1_1BB3CC(table, msg);
    char buf[0x10];

    if (key < 0) {
        return 0;
    }
    fn_1_13A2DC((u8*)buf, 0x10, lbl_1_data_A188, arg);
    return set_entry(table, key, fn_1_1A2B38(buf));
}

// 0x4BA9C: sets the entry for msg to the value of A17C (flag set) or A18C (flag clear).
extern "C" s32 fn_1_4BA9C(char* msg, u8 flag) {
    u8* table = (u8*)fn_1_1A23AC();
    s32 key = fn_1_1BB3CC(table, msg);
    char* str;

    if (key < 0) {
        return 0;
    }
    str = (flag != 0) ? lbl_1_data_A17C : lbl_1_data_A18C;
    return set_entry(table, key, fn_1_1A2B38(str));
}
