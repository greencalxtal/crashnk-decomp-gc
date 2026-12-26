// REL unit .text 0x179B38..0x179CDC (inside auto/tu_1798b0): formats the same
// tagged variant value as fn_1_1798B0 (type:8 | offset:24) through the
// variadic fn_1_13A2DC, or copies a string with fn_1_13A368 for type 5.

struct Cell {
    unsigned off : 24;
    signed char type;
};

static inline Cell unpackCell(unsigned word) {
    Cell c;
    c.type = word >> 24;
    c.off = word;
    return c;
}

extern "C" {
extern void* lbl_1_data_1E2C0;
void* memcpy(void*, const void*, unsigned long);
void fn_1_13A2DC(void* dst, int size, const char* fmt, ...);
void fn_1_13A368(void* dst, void* src, int size);

void fn_1_179B38(char* self, int row, int col, char* out, int ctx) {
    char* owner = *(char**)(self + 4);
    bool found = false;
    if (owner != 0) {
        char* desc = *(char**)(owner + 0xC);
        if (lbl_1_data_1E2C0 == *(void**)desc)
            found = true;
    }
    if (!found) {
        *out = 0;
        return;
    }
    char* desc = *(char**)(owner + 0xC);
    char* table = *(char**)(owner + 0x10);
    int stride = *(int*)(desc + 8);
    char* base = *(char**)(owner + 0x14);
    Cell cell = unpackCell(*(unsigned*)(table + (col + row * stride) * 4));
    char* payload = base + cell.off;
    switch (cell.type) {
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
