// REL unit .text 0x231510..0x2315E0 (inside auto/tu_231510): linear search of
// the 0x10-stride entry table at +0x68 for a key, returning the entry's object,
// its +0x14 field, or the default object.

extern "C" {
extern char lbl_1_data_33DC8[];
void* fn_1_253160(void*, void*);

void* fn_1_231510(char* self, void* key) {
    for (int i = 0; i < *(int*)(self + 0x6C); i++) {
        char* e = *(char**)(self + 0x68) + i * 0x10;
        if (*(unsigned char*)(e + 4) != 0)
            return *(void**)e;
        void* obj = *(void**)e;
        void* r = fn_1_253160(*(void**)(*(void**)((char*)*(void**)((char*)obj + 0x20) + 0xF8)), key);
        if (r != 0) {
            e = *(char**)(self + 0x68) + i * 0x10;
            if (*(unsigned char*)(e + 4) != 0)
                return *(void**)e;
            void* v = *(void**)((char*)r + 0x14);
            if (v != 0)
                return v;
            return lbl_1_data_33DC8;
        }
    }
    return lbl_1_data_33DC8;
}
}
