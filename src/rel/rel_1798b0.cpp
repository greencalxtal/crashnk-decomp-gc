// REL unit .text 0x1798B0..0x179A40 (inside auto/tu_1798b0): reads one tagged
// variant value out of a table (word = type:8 | offset:24, payload at
// base + offset) and returns it as float; 0.0f when the owner is absent or the
// type is unknown.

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
extern float lbl_1_rodata_16ED8;
void* memcpy(void*, const void*, unsigned long);

float fn_1_1798B0(char* self, int row, int col) {
    char* owner = *(char**)(self + 4);
    bool found = false;
    if (owner != 0) {
        char* desc = *(char**)(owner + 0xC);
        if (lbl_1_data_1E2C0 == *(void**)desc)
            found = true;
    }
    if (!found)
        return lbl_1_rodata_16ED8;
    char* desc = *(char**)(owner + 0xC);
    char* table = *(char**)(owner + 0x10);
    int stride = *(int*)(desc + 8);
    char* base = *(char**)(owner + 0x14);
    Cell cell = unpackCell(*(unsigned*)(table + (col + row * stride) * 4));
    char* payload = base + cell.off;
    switch (cell.type) {
    case 0:
        return lbl_1_rodata_16ED8;
    case 1:
        return (float)*(signed char*)payload;
    case 2: {
        short v;
        memcpy(&v, payload, 2);
        return (float)v;
    }
    case 3: {
        int v;
        memcpy(&v, payload, 4);
        return (float)v;
    }
    case 4: {
        float v;
        memcpy(&v, payload, 4);
        return v;
    }
    default:
        return lbl_1_rodata_16ED8;
    }
}
}
