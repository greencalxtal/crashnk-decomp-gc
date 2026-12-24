// CRI SJ ring buffer stream (.text 0x801AA724..0x801AAB38).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

#pragma auto_inline off  // retail calls these, it does not inline them

extern "C" {
void* memcpy(void* dst, const void* src, unsigned long n);
void fn_801AA048(void);
void fn_801AA094(void);
}

struct Ck {
    char* data;
    int len;
};

struct SjRbf {
    void* vt;       // +0x0
    int used;       // +0x4
    const void* uuid;  // +0x8
    int ndata;      // +0xC
    int nroom;      // +0x10
    int wpos;       // +0x14
    int rpos;       // +0x18
    char* buf;      // +0x1C
    int size;       // +0x20
    int extra;      // +0x24
    int cnt[2][2];  // +0x28
    void (*err)(void* obj, int code);  // +0x38
    void* errobj;   // +0x3C
};

extern "C" int fn_801AA724(SjRbf* h, int id, int nbyte, int* out) {
    int n;
    fn_801AA094();
    if (id == 0) {
        int cont = h->size - h->wpos + h->extra;
        n = h->nroom < cont ? h->nroom : cont;
        n = n < nbyte ? n : nbyte;
    } else if (id == 1) {
        int cont = h->size - h->rpos + h->extra;
        n = h->ndata < cont ? h->ndata : cont;
        n = n < nbyte ? n : nbyte;
    } else {
        n = 0;
        if (h->err)
            h->err(h->errobj, -3);
    }
    *out = n;
    fn_801AA048();
    return n == nbyte;
}

extern "C" void fn_801AA830(SjRbf* h, int id, Ck* ck) {
    if (ck->len <= 0 || ck->data == 0)
        return;
    fn_801AA094();
    if (id == 0) {
        int pos = (h->wpos + h->size - ck->len) % h->size;
        if (pos == (ck->data - h->buf) % h->size) {
            h->wpos = pos;
            h->nroom += ck->len;
        } else if (h->err) {
            h->err(h->errobj, -3);
        }
        h->cnt[0][0] -= ck->len;
    } else if (id == 1) {
        int pos = (h->rpos + h->size - ck->len) % h->size;
        if (pos == (ck->data - h->buf) % h->size) {
            h->rpos = pos;
            h->ndata += ck->len;
        } else if (h->err) {
            h->err(h->errobj, -3);
        }
        h->cnt[1][0] -= ck->len;
    } else {
        ck->len = 0;
        ck->data = 0;
        if (h->err)
            h->err(h->errobj, -3);
    }
    fn_801AA048();
}

extern "C" void fn_801AA9DC(SjRbf* h, int id, Ck* ck) {
    if (ck->len <= 0 || ck->data == 0)
        return;
    fn_801AA094();
    if (id == 1) {
        h->ndata += ck->len;
        int ofs = ck->data - h->buf;
        if (ofs < h->extra) {
            int n = h->extra - ofs;
            if (ck->len < n)
                n = ck->len;
            memcpy(h->buf + h->size + ofs, ck->data, n);
        }
        int end = ck->len + (ck->data - h->buf);
        if (end > h->size) {
            int n = end - h->size;
            if (ck->len < n)
                n = ck->len;
            memcpy(h->buf, h->buf + (end - n), n);
        }
        h->cnt[1][1] += ck->len;
    } else if (id == 0) {
        h->nroom += ck->len;
        h->cnt[0][1] += ck->len;
    } else {
        ck->len = 0;
        ck->data = 0;
        if (h->err)
            h->err(h->errobj, -3);
    }
    fn_801AA048();
}
