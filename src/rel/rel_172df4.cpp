// REL unit .text 0x172DF4..0x1730E0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame worker: refreshes the manager at self+0x4C, ticks the two
// sub-objects, then drains a linked list of entries (iterator at self+0x0C)
// while a millisecond budget (1000 / self+0x1C against the clock at
// self+0x20) allows work. Each entry is either handed to the time-slice
// processing (171908) or retired through 171868, and the budget stamp is
// refreshed at the end. Names are local placeholders: only offsets, slots and
// call targets are verified from retail.

extern "C" void* lbl_1_bss_49064;

extern "C" void fn_1_1783CC(void* p);
extern "C" void fn_1_1730E0(void* p);
extern "C" void fn_1_17461C(void* p);
extern "C" void fn_1_169A60(void** out, void* p);
extern "C" void fn_1_169A54(void** out, void* p);
extern "C" void fn_1_171908(void* p);
extern "C" void fn_1_169C58(void** out, void* p);
extern "C" void fn_1_169C4C(void** out, void* p);
extern "C" void fn_1_16D458(void* a, void* b, int c);
extern "C" void fn_1_171868(void* p, int a);
extern "C" void fn_1_16B4CC(void* p);
extern "C" void fn_1_1756DC(void* a, void* b);
extern "C" void fn_1_17502C(void* a, void* b);
extern "C" void fn_1_176294(void* p);
extern "C" void fn_1_174FC0(void* p);
extern "C" unsigned char fn_1_171680(void* p);
extern "C" void fn_1_175C7C(void* a, void* b, int c);
extern "C" void fn_1_171094(void* a, void* b);
extern "C" void fn_1_174754(void* a, void* b);
extern "C" void fn_1_170B24(void* a, void* b, unsigned char c, int d);

extern "C" void fn_1_172DF4(void* self) {
    char* p = (char*)self;
    char* g = (char*)lbl_1_bss_49064;
    unsigned int t1 = *(unsigned int*)(g + 0x9E8);
    unsigned int t2 = *(unsigned int*)(g + 0x9EC);
    fn_1_1783CC(*(void**)(p + 0x4C));
    fn_1_1730E0(p);
    fn_1_17461C(p);

    char* lst = *(char**)(p + 0x0C);
    void* it;
    fn_1_169A60(&it, *(void**)(lst + 4));
    *(void**)(lst + 8) = it;
    void* end;
    fn_1_169A54(&end, *(void**)(lst + 4));
    void* cur;
    if (*(void**)(lst + 8) == end) {
        cur = 0;
    } else {
        cur = *(void**)(*(char**)(lst + 8) + 8);
    }
    while (cur != 0) {
        if (t1 - *(unsigned int*)(p + 0x20) < 1000u / *(unsigned int*)(p + 0x1C)) {
            fn_1_171908(cur);
            if (*(unsigned int*)((char*)cur + 0x0C) == *(unsigned int*)(p + 0x18)) {
                void* r26 = *(void**)((char*)cur + 0xAC);
                void* it2;
                fn_1_169C58(&it2, r26);
                for (;;) {
                    void* end2;
                    fn_1_169C4C(&end2, r26);
                    if (it2 == end2) {
                        break;
                    }
                    fn_1_16D458(*(void**)(g + 4), *(void**)((char*)it2 + 8), 0);
                    it2 = *(void**)it2;
                }
            }
        } else {
            fn_1_171868(cur, 0);
            if (*(unsigned char*)((char*)cur + 0x10) == 0 &&
                *(unsigned char*)((char*)cur + 0x28) != 0) {
                fn_1_16B4CC(*(void**)(g + 0x18));
                unsigned short n = *(unsigned short*)((char*)cur + 0x82);
                void* v = *(void**)((char*)cur + 0x40 + (n % 16) * 4);
                *(int*)((char*)v + 0x10) = 0;
                *(int*)((char*)v + 0x0C) = 0;
                fn_1_1756DC(p, cur);
                fn_1_17502C(p, cur);
                if (fn_1_171680(cur) == 0) {
                    char* l2 = *(char**)(p + 0x0C);
                    void* e5;
                    fn_1_169A54(&e5, *(void**)(l2 + 4));
                    if (*(void**)(l2 + 8) != e5) {
                        *(void**)(l2 + 8) = *(void**)*(void**)(l2 + 8);
                        void* e6;
                        fn_1_169A54(&e6, *(void**)(l2 + 4));
                    }
                    fn_1_175C7C(p, cur, 2);
                } else {
                    fn_1_171094(cur, *(void**)(g + 0x18));
                    fn_1_174754(p, cur);
                    fn_1_170B24(cur, *(void**)(g + 0x18), *(unsigned char*)(p + 0x2D), 1);
                }
            }
        }
        char* l = *(char**)(p + 0x0C);
        void* e3;
        fn_1_169A54(&e3, *(void**)(l + 4));
        void* first = *(void**)(l + 8);
        if (first == e3) {
            cur = 0;
        } else {
            *(void**)(l + 8) = *(void**)first;
            void* e4;
            fn_1_169A54(&e4, *(void**)(l + 4));
            void* f2 = *(void**)(l + 8);
            if (f2 == e4) {
                cur = 0;
            } else {
                cur = *(void**)((char*)f2 + 8);
            }
        }
    }
    if (t1 - *(unsigned int*)(p + 0x20) >= 1000u / *(unsigned int*)(p + 0x1C)) {
        *(int*)(p + 0x38) = 0;
        fn_1_176294(p);
        fn_1_174FC0(p);
        *(unsigned int*)(p + 0x20) = t1;
        *(unsigned int*)(p + 0x24) = t2;
    }
}
