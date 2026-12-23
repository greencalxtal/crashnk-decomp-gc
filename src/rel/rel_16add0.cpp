// main_rel unit .text 0x16ADD0-0x16AF98: destructor of the object built by
// fn_1_16A808. Names are local placeholders.
typedef unsigned char u8;
typedef unsigned int u32;

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);  // 0x1C
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void free(void* p);  // 0x2C
};

struct Buffer {
    Allocator* a;
    void* data;
};

struct Ring {
    Allocator* a;
    Buffer* buf;
};

struct Holder {
    Allocator* a;
    Ring* ring;
};

// Object at self+0x04: vtable pointer at its +0x04, method in slot 0x0C.
struct VBase {
    int unk0;
};
struct Stopper : VBase {
    virtual void v08();
    virtual void stop();  // 0x0C
};

extern "C" {
extern char lbl_1_data_BE0[];
extern char lbl_1_data_C10[];
extern char lbl_1_data_AAC0[];
void fn_80006E00(void* p);
}

// Retail only skips the inner free when a level is null and still reads the
// allocator through the null pointer.
static inline void destroy(Holder* h) {
    if (h != 0) {
        Ring* r = h->ring;
        if (r != 0) {
            Buffer* b = r->buf;
            if (b != 0) {
                b->a->free(b->data);
            }
            b->a->free(b);
        }
        r->a->free(r);
    }
    h->a->free(h);
}

extern "C" char* fn_1_16ADD0(char* self, short flags) {
    if (self != 0) {
        if (*(u8*)(self + 0x20) != 0) {
            (*(Allocator**)(self + 0x38))->free(*(void**)(self + 0x44));
            destroy(*(Holder**)(self + 0x40));
            destroy(*(Holder**)(self + 0x3C));
        }
        (*(Stopper**)(self + 0x04))->stop();
        // Vtable pointer of the member at +0x24, rewound as its bases die.
        *(void**)(self + 0x24) = lbl_1_data_AAC0;
        *(void**)(self + 0x24) = lbl_1_data_BE0;
        *(void**)(self + 0x24) = lbl_1_data_C10;
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
