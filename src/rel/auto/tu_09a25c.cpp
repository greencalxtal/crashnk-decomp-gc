// REL unit .text 0x9A25C..0x9A4E4 (fn_1_9A25C, fn_1_9A4C8).
//
// fn_1_9A25C loads the kart repel table: four rows of four values from the
// "physics/kartrepel.csv" manager (fn_1_6EE4 / fn_1_1798B0), stores the
// squared first column of each row and the other three values of each row
// into the object at +0x28..+0x68, then notifies the manager through its
// vtable slot 0x2C and finishes with fn_1_234B0C.
// fn_1_9A4C8 zeroes the four floats at its argument.
//
// Call order and the store order follow retail exactly.

typedef signed int s32;
typedef float f32;

// Interface whose notify method sits at vtable offset 0x2C (9 dummy slots).
struct RepelIface {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void notify(void*** mgr);
};

struct RepelObj {
    void* unk0;        // 0x00
    unsigned char pad04[0x24];
    f32 row[16];       // 0x28..0x68: four rows of [sq, b, c, d]
};

extern "C" {
extern s32 lbl_1_bss_E78;
extern char lbl_1_data_FC90[];   // "physics/kartrepel.csv"
extern char lbl_1_data_FCA8[];   // vtable of the repel object
extern f32 lbl_1_rodata_14B98;   // zero constant used by fn_1_9A4C8

void fn_1_2347AC(void* obj, s32 a, s32 b);
void fn_80007024(void* obj, void (*fn)(void*), s32 a, s32 b, s32 c);
void*** fn_1_6EE4(s32 id, char* path, s32* idp);
void fn_1_179780(void*** mgr, s32 a, s32 b);
f32 fn_1_1798B0(void*** mgr, s32 row, s32 col);
void fn_1_179630(void*** mgr, s32 a);
void fn_1_234B0C(void* obj);
void fn_1_9A4C8(void* arg0);

RepelObj* fn_1_9A25C(RepelObj* obj) {
    f32 a, b, c, d;

    fn_1_2347AC(obj, 0, 0);
    obj->unk0 = lbl_1_data_FCA8;
    fn_80007024((char*)obj + 0x28, fn_1_9A4C8, 0, 0x10, 4);
    void*** mgr = fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_FC90, &lbl_1_bss_E78);
    fn_1_179780(mgr, 0, 0);

    // row 2: squared col 0, then cols 1..3
    d = fn_1_1798B0(mgr, 2, 3);
    c = fn_1_1798B0(mgr, 2, 2);
    b = fn_1_1798B0(mgr, 2, 1);
    a = fn_1_1798B0(mgr, 2, 0);
    obj->row[0] = a * a;
    obj->row[1] = b;
    obj->row[2] = c;
    obj->row[3] = d;

    // row 3
    d = fn_1_1798B0(mgr, 3, 3);
    c = fn_1_1798B0(mgr, 3, 2);
    b = fn_1_1798B0(mgr, 3, 1);
    a = fn_1_1798B0(mgr, 3, 0);
    obj->row[4] = a * a;
    obj->row[5] = b;
    obj->row[6] = c;
    obj->row[7] = d;

    // row 4
    d = fn_1_1798B0(mgr, 4, 3);
    c = fn_1_1798B0(mgr, 4, 2);
    b = fn_1_1798B0(mgr, 4, 1);
    a = fn_1_1798B0(mgr, 4, 0);
    obj->row[8] = a * a;
    obj->row[9] = b;
    obj->row[10] = c;
    obj->row[11] = d;

    // row 5
    d = fn_1_1798B0(mgr, 5, 3);
    c = fn_1_1798B0(mgr, 5, 2);
    b = fn_1_1798B0(mgr, 5, 1);
    a = fn_1_1798B0(mgr, 5, 0);
    obj->row[12] = a * a;
    obj->row[13] = b;
    obj->row[14] = c;
    obj->row[15] = d;

    fn_1_179630(mgr, -1);
    RepelIface* p = (RepelIface*)*mgr;
    p->notify(mgr);
    fn_1_234B0C(obj);
    return obj;
}

void fn_1_9A4C8(void* arg0) {
    f32* f = (f32*)arg0;
    f32 z = lbl_1_rodata_14B98;
    f[0] = z;
    f[1] = z;
    f[2] = z;
    f[3] = z;
}
}
