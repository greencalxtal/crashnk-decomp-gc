// REL unit .text 0x1CD178..0x1CD31C (auto/tu_1cd178): fn_1_1CD178 loads a
// named table from the reader returned by fn_1_6EE4 (45 entries: a name
// string at lbl_1_data_26CE8 and an int at lbl_1_data_26880, parsed by
// fn_1_1CD2D8). Both paths end with a virtual call through the reader.

typedef int s32;
typedef unsigned int u32;

extern "C" {
void* memset(void*, int, unsigned long);
int strcmp(const char* a, const char* b);
int sscanf(const char* str, const char* fmt, ...);

extern void* lbl_1_bss_E78;
extern s32 lbl_1_data_26880[45];
extern const char* lbl_1_data_26CE8[45];
extern const char lbl_1_data_26D9C[];

void* fn_1_6EE4(void* g, char* name);
u32 fn_1_1796E8(void* r);
s32 fn_1_179734(s32 a);
void fn_1_179630(void* reader, s32 flags);
void fn_1_179B38(void* src, s32 line, s32 column, char* out, s32 size);
}

// reader->sub->vtable[0x2C](sub, reader)
static void call_slot_2c(void* reader) {
    void* sub = *(void**)reader;
    void* vt = *(void**)sub;
    ((void (*)(void*, void*))(*(void**)((char*)vt + 0x2C)))(sub, reader);
}

extern "C" s32 fn_1_1CD2D8(char* text) {
    s32 value;
    if (sscanf(text, lbl_1_data_26D9C, &value) == 1) return value;
    return 0;
}

extern "C" void fn_1_1CD178(char* name) {
    memset(lbl_1_data_26880, 0, 0xB4);
    void* reader = fn_1_6EE4(lbl_1_bss_E78, name);
    if (!reader) return;
    if (fn_1_1796E8(reader) < 1 || fn_1_179734((s32)reader) != 2) {
        fn_1_179630(reader, -1);
        call_slot_2c(reader);
        return;
    }
    for (s32 index = 0; index < (s32)fn_1_1796E8(reader); index++) {
        char first[0x28];
        char second[0x28];
        fn_1_179B38(reader, index, 0, first, 0x28);
        fn_1_179B38(reader, index, 1, second, 0x28);
        for (s32 k = 0; k < 45; k++) {
            if (strcmp(first, lbl_1_data_26CE8[k]) == 0) {
                lbl_1_data_26880[k] = fn_1_1CD2D8(second);
                break;
            }
        }
    }
    fn_1_179630(reader, -1);
    call_slot_2c(reader);
}
