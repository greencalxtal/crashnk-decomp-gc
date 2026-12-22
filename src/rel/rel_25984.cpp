// REL unit .text 0x25984..0x25A08: a countdown/remainder helper and two
// guarded field setters.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

extern "C" int fn_1_169024(void* p, void*);

// Subtracts the stored budget (0x40) from the value fn_1_169024 reports and
// returns what is left over.
extern "C" int fn_1_25984(void* p, void* a2) {
    int n = fn_1_169024(p, a2);
    int budget = *(int*)((char*)p + 0x40);
    if (budget != 0) {
        if (budget > n) {
            *(int*)((char*)p + 0x40) = budget - n;
            n = 0;
        } else {
            n -= budget;
            *(int*)((char*)p + 0x40) = 0;
        }
    }
    return n;
}

extern "C" void fn_1_259E0(void* p, int v) {
    if (*(unsigned char*)((char*)p + 0x3C) == 0) {
        *(int*)((char*)p + 0x0C) = v;
    }
}

extern "C" void fn_1_259F4(void* p, int v) {
    if (*(unsigned char*)((char*)p + 0x3C) == 0) {
        *(int*)((char*)p + 8) = v;
    }
}
