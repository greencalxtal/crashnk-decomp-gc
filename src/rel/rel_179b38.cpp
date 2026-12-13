// REL unit .text 0x179B38..0x179CDC (inside auto/tu_1798b0): formats the same
// tagged variant value as fn_1_1798B0 (type:8 | offset:24) through the
// variadic fn_1_13A2DC, or copies a string with fn_1_13A368 for type 5.

extern "C" {
extern void* lbl_1_data_1E2C0;
void* memcpy(void*, const void*, unsigned long);
void fn_1_13A2DC(void* dst, int size, const char* fmt, ...);
void fn_1_13A368(void* dst, void* src, int size);

void fn_1_179B38(char* self, int row, int col, char* out, int ctx) {
    char* owner = *(char**)(self + 4);
    int found = 0;
    if (owner != 0) {
        char* desc = *(char**)(owner + 0xC);
        if (lbl_1_data_1E2C0 == *(void**)desc)
            found = 1;
    }
    if (!found) {
        *out = 0;
        return;
    }
    char* desc = *(char**)(owner + 0xC);
    char* table = *(char**)(owner + 0x10);
    int stride = *(int*)(desc + 8);
    char* base = *(char**)(owner + 0x14);
    unsigned word = *(unsigned*)(table + (row * stride + col) * 4);
    char* payload = base + (word & 0x00FFFFFFu);
    switch ((signed char)(word >> 24)) {
    case 0:
        *out = 0;
        break;
    case 1:
        fn_1_13A2DC(out, ctx, (char*)&lbl_1_data_1E2C0 + 8, *(signed char*)payload);
        break;
    case 2: {
        short v;
        memcpy(&v, payload, 2);
        fn_1_13A2DC(out, ctx, (char*)&lbl_1_data_1E2C0 + 8, v);
        break;
    }
    case 3: {
        int v;
        memcpy(&v, payload, 4);
        fn_1_13A2DC(out, ctx, (char*)&lbl_1_data_1E2C0 + 8, v);
        break;
    }
    case 4: {
        float v;
        memcpy(&v, payload, 4);
        fn_1_13A2DC(out, ctx, (char*)&lbl_1_data_1E2C0 + 8, v);
        break;
    }
    case 5:
        fn_1_13A368(out, payload, ctx);
        break;
    }
}
}
