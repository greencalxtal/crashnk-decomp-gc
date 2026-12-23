// REL unit .text 0x1A0B04..0x1A0D28 (GUI, front-end screens): two functions.
//
// fn_1_1A0B04 (436 B): read a record count from the stream, then per 16-byte
// record find its name in the table at lbl_1_bss_4B0A0 and swap the matching
// entry towards the record index. Returns the AND of the per-record results.
// fn_1_1A0CB8 (112 B): call the handler stored in table entry idx with arg.
//
// EQUIVALENT, not matching: same calls, argument values, offsets and branch
// structure as build/GCNE7D/main_rel/asm/auto/tu_1a0b04.s. Register allocation
// and the frame layout differ.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
extern void* lbl_1_bss_4B0A0;
void* memcpy(void*, const void*, unsigned long);
int strcmp(const char* a, const char* b);
void* fn_1_1B8E40(u32 size);
void fn_1_1B8EB8(void* p);
}

// Stream reader: the cursor lives at +0xC.
struct Reader {
    u8 pad0[0xC];
    u8* cur;
};

// Table at lbl_1_bss_4B0A0: entries at +4 (8-byte records), count at +0x10.
struct NameEntry {
    const char* name;
    void* value;
};

struct NameTable {
    u8 pad0[4];
    NameEntry* entries;
    u8 pad8[8];
    s32 count;
};

static void read_bytes(Reader* r, void* dst, u32 n) {
    memcpy(dst, r->cur, n);
    r->cur += n;
}

// fn_1_1A0B04 (0x1A0B04, 436 bytes): the record count is the first u32 of the
// stream; each record is 16 bytes of name. The matched entry is swapped with
// the entry at the record index (only when both are in range and differ).
extern "C" u32 fn_1_1A0B04(Reader* r) {
    u32 count;
    u32 result = 1;
    read_bytes(r, &count, 4);
    for (s32 i = 0; i < (s32)count; i++) {
        char name[16];
        read_bytes(r, name, 16);
        NameTable* t = (NameTable*)lbl_1_bss_4B0A0;
        u8 flag = 0;
        s32 miss = 0;  // local_1c: entries passed before the match
        for (s32 j = 0; j < t->count; j++) {
            NameEntry* e = &t->entries[j];
            if (strcmp(e->name, name) != 0) {
                miss++;
                continue;
            }
            s32 a = miss;
            s32 b = i;
            if (a >= 0 && a < t->count && b >= 0 && b < t->count) {
                if (a != b) {
                    void* tmp = fn_1_1B8E40(8);
                    u8* base = (u8*)t->entries;
                    memcpy(tmp, base + a * 8, 8);
                    memcpy(base + a * 8, base + b * 8, 8);
                    memcpy(base + b * 8, tmp, 8);
                    fn_1_1B8EB8(tmp);
                }
                flag = 1;
            }
            break;
        }
        result &= flag;
    }
    return result;
}

// fn_1_1A0CB8 (0x1A0CB8, 112 bytes): dispatch through entry idx of the table.
extern "C" u32 fn_1_1A0CB8(s32 idx, void* arg) {
    typedef u32 (*Handler)(void*);
    NameTable* t = (NameTable*)lbl_1_bss_4B0A0;
    NameEntry* e = (idx < 0 || idx >= t->count) ? 0 : &t->entries[idx];
    if (!e) {
        return 0;
    }
    return ((Handler)(e->value))(arg);
}
