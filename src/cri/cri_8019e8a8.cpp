// cri unit .text 0x8019E8A8-0x8019EAC4
// Lock counter, and the server step of the eight ADX players.

struct CriChunk {
    short* data;
    int len;
};

struct CriSj {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void get(int id, int len, CriChunk* ck);
    virtual void unget(int id, CriChunk* ck);
};

struct AdxOut {
    int pad0;
    short c0;
    short c1;
    char pad8[0x80];
    AdxOut* child;  // 0x88
};

struct AdxPlayer {
    char used;           // 0x00
    signed char stat;    // 0x01
    short pad2;
    CriSj* sj[2];        // 0x04
    int x0C;
    char pad10[0x1C];
    int x2C;
    char pad30[0x28];
    int n;               // 0x58
    int x5C;
    int pad60;
    int x64;
    char pad68[0x18];
    AdxOut* out[2];      // 0x80
    short cur0[2];       // 0x88
    short cur1[2];       // 0x8C
    char pad90[0x238];
    short new0[2];       // 0x2C8
    short new1[2];       // 0x2CC
    char pad2D0[0x20];
};

#pragma optimize_for_size off
#pragma use_lmw_stmw on

extern "C" {
int fn_8019F3B4(AdxPlayer* p, int arg);
void fn_8019EAC4(AdxPlayer* p);
void fn_8019DE44(int cutoff, int rate, short* c0, short* c1);
void fn_8019E934(AdxPlayer* p);
extern int lbl_80261C98;
extern AdxPlayer lbl_80262670[];

void fn_8019E8A8(void) {
    lbl_80261C98--;
}

void fn_8019E8C0(void) {
    lbl_80261C98++;
}

void fn_8019E8D8(void) {
    AdxPlayer* p = lbl_80262670;
    for (int i = 0; i < 8; i++, p++) {
        if (p->used == 1) {
            fn_8019E934(p);
        }
    }
}

void fn_8019E934(AdxPlayer* p) {
    if (p->stat == 1) {
        int arg = p->x0C;
        int i;
        for (i = 0; i < p->n; i++) {
            CriChunk ck;
            p->sj[i]->get(1, 2, &ck);
            if (ck.len == 0) {
                break;
            }
            p->new0[i] = p->new1[i] = ck.data[0];
            p->sj[i]->unget(1, &ck);
        }
        if (i >= p->n) {
            int j;
            for (j = 0; j < p->n; j++) {
                p->cur0[j] = p->new0[j];
                p->cur1[j] = p->new1[j];
            }
            int r = fn_8019F3B4(p, arg);
            if (r != 0) {
                p->x2C += r;
                for (j = 0; j < p->n; j++) {
                    AdxOut* o = p->out[j];
                    short c0, c1;
                    fn_8019DE44((short)p->x64, p->x5C, &c0, &c1);
                    o->c0 = c0;
                    o->c1 = c1;
                    o->child->c0 = c0;
                    o->child->c1 = c1;
                }
                p->stat = 2;
            }
        }
    } else if (p->stat == 2) {
        fn_8019EAC4(p);
    }
}
}
