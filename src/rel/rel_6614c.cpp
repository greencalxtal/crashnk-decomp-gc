// main_rel unit .text 0x6614C-0x665E0: the type-to-table lookup (fn_1_6614C),
// the sub-object flag setter (fn_1_661D4) and the big type switch that
// rebuilds the driver's pair of lookups (fn_1_661F4).
//
// EQUIVALENT, not matching (see the equivalents log): same calls, argument
// values and branch structure as the retail disassembly. fn_1_6614C maps the
// ten types 0x11..0x1A to the table entries at lbl_1_data_CE70 in the order of
// the retail case blocks (the jump table is not re-read here).

#include "fake_tgmath.h"
#include "rel/drv_64170.h"

#define WORD(p, o) (*(u32*)((u8*)(p) + (o)))
#define BYTE(p, o) (*(u8*)((u8*)(p) + (o)))
#define PTR(p, o) (*(void**)((u8*)(p) + (o)))

extern char lbl_1_data_CE70[];
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_22108;

extern "C" {
void fn_1_9F060(void* a, int b, int c, void* d, void* e);
void* fn_1_665E0(void* self, int id, int k, void* a, void* b);
void fn_1_675CC(void* p, void* q);
void fn_1_2D6E8(void* a, void* b);
}

// Table entry for a type byte; 0 for types outside 0x11..0x1A.
extern "C" void* fn_1_6614C(u32 type) {
    u8* base = (u8*)lbl_1_data_CE70;
    switch ((u8)type) {
        case 0x11: return base + 0x4;
        case 0x12: return base + 0xC;
        case 0x13: return base + 0x14;
        case 0x14: return base + 0x1C;
        case 0x15: return base + 0x24;
        case 0x16: return base + 0x2C;
        case 0x17: return base + 0x34;
        case 0x18: return base + 0x40;
        case 0x19: return base + 0x4C;
        case 0x1A: return base + 0x58;
        default: return 0;
    }
}

// Sets the +0x24C flag when the object's bit 1 (0x38) is set; a null object
// does nothing.
extern "C" void fn_1_661D4(void* self, void* obj) {
    if (obj == 0) return;
    if ((WORD(obj, 0x38) & 2) == 0) return;
    BYTE(self, 0x24C) = 1;
}

// Type switch on the current record at lbl_1_bss_27C0 (+0x50). Each branch
// runs fn_1_9F060 to fill two scratch slots, then fn_1_665E0 for one entry and
// hands its sub-object to fn_1_675CC and fn_1_2D6E8. The two-entry cases
// pass the previous result to the second fn_1_675CC, as retail does.
extern "C" void fn_1_661F4(void* self, void* arg) {
    void* obj = lbl_1_bss_27C0;
    int type = *(int*)((u8*)obj + 0x50);
    u8 t1[16];
    u8 t2[16];
#define P(a, b) fn_1_9F060(lbl_1_bss_22108, a, b, t1, t2)
#define Q(id, k) fn_1_665E0(self, id, k, t1, t2)
#define S(res, x) fn_1_675CC(PTR(res, 0x240), x)
#define F(x) fn_1_2D6E8(arg, x)

    if (type >= 0xb) {
        if (type == 0x14) {
            P(1, 0);
            void* r28 = Q(0x15, 1);
            S(r28, r28);
            F(r28);
            P(2, 0);
            void* r29 = Q(0x19, 2);
            S(r29, r28);
            F(r29);
            P(3, 0);
            void* old = r28;
            r28 = Q(0x1A, 3);
            S(r28, old);
            F(r28);
        } else if (type >= 0xb && type <= 0xd) {
            P(1, 0);
            void* r29 = Q(0x14, 1);
            S(r29, r29);
            F(r29);
            P(2, 0);
            void* r28 = Q(0x17, 2);
            S(r28, r29);
            F(r28);
            P(3, 0);
            r28 = Q(0x18, 3);
            S(r28, r29);
            F(r28);
        }
        return;
    }
    if (type >= 5) {
        if (type >= 8) {
            P(1, 0);
            void* r29 = Q(0x13, 1);
            S(r29, r29);
            F(r29);
            P(2, 0);
            void* old = r29;
            r29 = Q(0x16, 2);
            S(r29, old);
            F(r29);
        } else {
            P(1, 0);
            void* res = Q(0x12, 1);
            S(res, res);
            F(res);
        }
    } else if (type >= 2) {
        P(1, 0);
        void* res = Q(0x11, 1);
        S(res, res);
        F(res);
    }

#undef P
#undef Q
#undef S
#undef F
}
