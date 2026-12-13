// REL unit .text 0x1798B0..0x179A40 (inside auto/tu_1798b0): reads one tagged
// variant value out of a table (word = type:8 | offset:24, payload at
// base + offset) and returns it as float; 0.0f when the owner is absent or the
// type is unknown.

extern "C" {
extern void* lbl_1_data_1E2C0;
extern float lbl_1_rodata_16ED8;
void* memcpy(void*, const void*, unsigned long);

float fn_1_1798B0(char* self, int row, int col) {
    char* owner = *(char**)(self + 4);
    int found = 0;
    if (owner != 0) {
        char* desc = *(char**)(owner + 0xC);
        if (lbl_1_data_1E2C0 == *(void**)desc)
            found = 1;
    }
    if (!found)
        return lbl_1_rodata_16ED8;
    char* desc = *(char**)(owner + 0xC);
    char* table = *(char**)(owner + 0x10);
    int stride = *(int*)(desc + 8);
    char* base = *(char**)(owner + 0x14);
    unsigned word = *(unsigned*)(table + (row * stride + col) * 4);
    char* payload = base + (word & 0x00FFFFFFu);
    switch ((signed char)(word >> 24)) {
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
