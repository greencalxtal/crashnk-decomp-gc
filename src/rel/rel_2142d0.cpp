// REL unit .text 0x2142D0..0x2144E4.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// State-machine tick: drops the object at +0x18 (state 2, notify, slot
// +0x58), polls the object at +0x14 through slot +0x54 while flag bit 0x4 is
// set, maps the +0x10 state to a state word on that object, then retires it
// when fn_1_214754 reports done. Flag bit 0x4 is set and bit 0x2 cleared on
// retirement. Names are local placeholders: only offsets, slots and call
// targets are verified from retail.

struct Ref {
    char pad[4];
    int count;      // 0x04
};

struct VTable {
    char pad[0x54];
    unsigned char (*slot54)(void* self, void* arg);   // 0x54
    void (*slot58)(void* self, void* arg);            // 0x58
};

extern "C" unsigned char fn_1_214754(void* a, void* b);
extern "C" void fn_800590E4(void* p);

extern "C" void fn_1_2142D0(void* self) {
    char* p = (char*)self;
    if (*(void**)(p + 0x18) != 0) {
        *(int*)(*(char**)(p + 0x18) + 0x24) = 2;
        fn_1_214754(*(void**)(p + 0x18), *(void**)(p + 0x0C));
        void* o18 = *(void**)(p + 0x18);
        VTable* vt = *(VTable**)o18;
        vt->slot58(o18, *(void**)(p + 0x0C));
        Ref* r = *(Ref**)(p + 0x18);
        if (r != 0) {
            r->count = r->count - 1;
            if ((r->count & 0x7FFFFF) == 0) {
                fn_800590E4(r);
            }
        }
        *(void**)(p + 0x18) = 0;
    }
    int done = 0;
    while ((*(unsigned int*)(p + 8) & 4) != 0 && *(void**)(p + 0x14) != 0) {
        void* obj = *(void**)(p + 0x14);
        VTable* vt = *(VTable**)obj;
        if (vt->slot54(obj, *(void**)(p + 0x0C)) != 0) {
            *(unsigned int*)(p + 8) = *(unsigned int*)(p + 8) & ~4u;
            done = 1;
            break;
        }
        Ref* r = *(Ref**)(p + 0x14);
        if (r != 0) {
            r->count = r->count - 1;
            if ((r->count & 0x7FFFFF) == 0) {
                fn_800590E4(r);
            }
        }
        *(void**)(p + 0x14) = 0;
    }
    switch (*(int*)(p + 0x10)) {
    case 0:
        if (done != 0 && (*(unsigned int*)(p + 8) & 2) != 0) {
            *(int*)(*(char**)(p + 0x14) + 0x24) = 1;
        }
        break;
    case 1:
        if (*(void**)(p + 0x14) != 0) {
            *(int*)(*(char**)(p + 0x14) + 0x24) = 1;
        }
        break;
    case 2:
        if (*(void**)(p + 0x14) != 0) {
            *(int*)(*(char**)(p + 0x14) + 0x24) = 2;
        }
        break;
    }
    if (*(void**)(p + 0x14) != 0) {
        if (fn_1_214754(*(void**)(p + 0x14), *(void**)(p + 0x0C)) == 0) {
            void* obj = *(void**)(p + 0x14);
            VTable* vt = *(VTable**)obj;
            vt->slot58(obj, *(void**)(p + 0x0C));
            Ref* r = *(Ref**)(p + 0x14);
            if (r != 0) {
                r->count = r->count - 1;
                if ((r->count & 0x7FFFFF) == 0) {
                    fn_800590E4(r);
                }
            }
            *(void**)(p + 0x14) = 0;
            *(unsigned int*)(p + 8) = (*(unsigned int*)(p + 8) | 4u) & ~2u;
        }
    }
    *(int*)(p + 0x10) = 0;
}
