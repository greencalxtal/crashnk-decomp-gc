// cri unit .text 0x8019E700-0x8019E8A8
// Runs a decoder over one 0x400-byte ring to read a stream's header, then copies the
// consumed data back to the source. Hangs, as retail does, if no data is available.

struct CriChunk {
    void* data;
    int len;
};

// vtable slots from the asm: destroy 0x0C, get 0x18, put 0x20
struct CriSj {
    virtual void v08();
    virtual void destroy();
    virtual void v10();
    virtual void v14();
    virtual void get(int id, int len, CriChunk* ck);
    virtual void unget(int id, CriChunk* ck);
    virtual void put(int id, CriChunk* ck);
};

#pragma optimize_for_size off
#pragma use_lmw_stmw on

extern "C" {
void* memcpy(void* dst, const void* src, unsigned long n);
void fn_8019F370(void);
void fn_8019F32C(void);
CriSj* fn_801AAE04(void* buf, int size, int xsize);
CriSj* fn_801AA508(void* buf, int size);
void* fn_8019ED08(int n, CriSj** sj, CriSj* chan);
void fn_8019EB50(void* h, int a, int b, int c);
void fn_8019EB78(void* h);
void fn_8019E8D8(void);
void fn_8019EB6C(void* h);
void fn_8019EC7C(void* h);
extern char lbl_80261858[];
extern char lbl_80261898[];

void fn_8019E700(char* obj, int a, int b, int c) {
    fn_8019F370();
    CriSj* chan = fn_801AAE04(lbl_80261898, 0x400, 0);
    CriSj* sj[2];
    sj[0] = fn_801AA508(lbl_80261858, 0x20);
    sj[1] = fn_801AA508(lbl_80261858 + 0x20, 0x20);
    CriSj* src = *(CriSj**)(obj + 0x14);
    void* h = fn_8019ED08(2, sj, chan);
    fn_8019EB50(h, a, b, c);
    fn_8019EB78(h);
    fn_8019E8D8();
    CriChunk in;
    chan->get(1, 0x400, &in);
    if (in.len == 0) {
        for (;;) {
        }
    }
    CriChunk out;
    src->get(0, in.len, &out);
    if (out.len < in.len) {
        for (;;) {
        }
    }
    memcpy(out.data, in.data, in.len);
    chan->put(0, &in);
    src->put(1, &out);
    fn_8019EB6C(h);
    fn_8019EC7C(h);
    chan->destroy();
    sj[1]->destroy();
    sj[0]->destroy();
    fn_8019F32C();
}
}
