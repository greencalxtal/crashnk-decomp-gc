// main_rel unit .text 0x20E0A8-0x20E1B0: per-node callback of the trail traversal.
typedef unsigned char u8;

class Node {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00A();
    virtual void v00B();
    virtual void v00C();
    virtual void v00D();
    virtual void v00E();
    virtual void v00F();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01A();
    virtual void v01B();
    virtual void v01C();
    virtual void v01D();
    virtual void v01E();
    virtual void v01F();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void m9C(void*); // 0x9C
    virtual void mA0(void*, int); // 0xA0
};

extern "C" {
extern u8 lbl_1_data_2EEC0;
extern void* lbl_8023F728[];
extern void* lbl_1_bss_5D224[];
u8 fn_8005A5AC(void* obj, void* meta);
int fn_801362B8(void* a, void* b);
void fn_1_20E760(Node* self, void* a);
}

static inline void* dynCast(void* obj, void** meta) {
    if (obj != 0 && fn_8005A5AC(obj, meta[0]))
        return obj;
    return 0;
}

extern "C" int fn_1_20E0A8(void* a, void* b) {
    if (lbl_1_data_2EEC0)
        return 0;
    void* ta = dynCast(a, lbl_8023F728);
    Node* tb = (Node*)dynCast(b, lbl_1_bss_5D224);
    if (fn_801362B8(a, b) == 2)
        return 2;
    tb->m9C(ta);
    fn_1_20E760(tb, ta);
    tb->mA0(ta, 0);
    return 0;
}
