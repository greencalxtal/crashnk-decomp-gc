// REL unit .text 0x69170..0x69230 (inside auto/tu_069170): clears every
// 0x54-stride slot whose id matches and whose +0x50 object is set, releasing
// the object's refcount; id 1 first runs a global teardown.

extern "C" {
extern char* lbl_1_bss_4604;
void fn_1_11458(void*);
void fn_800590E4(void*);

void fn_1_69170(char* self, int id) {
    if (id == 1)
        fn_1_11458(lbl_1_bss_4604);
    char* e;
    for (int i = 0; i < *(int*)(self + 0x1F8C); i++) {
        e = self + i * 0x54;
        if ((signed char)*(e + 0xC) != 0 && *(int*)(e + 0x54) == id) {
            char* obj = *(char**)(e + 0x50);
            if (obj != 0) {
                volatile int* cnt = (int*)(obj + 4);
                *cnt = *cnt - 1;
                if ((*cnt & 0x7FFFFF) == 0)
                    fn_800590E4(obj);
                *(void**)(e + 0x50) = 0;
                *(char*)(e + 0xC) = 0;
                *(int*)(e + 0x4C) = 0;
            }
        }
    }
}
}
