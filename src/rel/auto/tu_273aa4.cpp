// main_rel unit .text 0x273AA4-0x274530: std::vector fill-constructor (4-byte
// elements) and insert(pos, n, value) for 0x60-byte elements.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1AA38[];
extern char lbl_1_rodata_1AA70[];
extern char lbl_1_rodata_1AA8C[];

extern "C" {
u32 strlen(const char* s);
char* strcpy(char* dst, const char* src);
void* fn_80006D70(u32 size);
void fn_1_258AA8(void** out, void* buf);
void fn_1_2588C4(void*);
void fn_800081C4(const char* str, void** exc, void* dtor);
void* fn_1_236CD0(u32 size, int align);
}

inline void* operator new(unsigned long, void* p) { return p; }

static inline void LengthError(const char* msg) {
    void* exc[2];
    exc[0] = lbl_1_data_35578;
    exc[0] = lbl_1_data_35568;
    fn_1_258AA8(&exc[1], fn_80006D70(strlen(msg) + 1));
    strcpy((char*)exc[1], msg);
    exc[0] = lbl_1_data_35558;
    fn_800081C4(lbl_1_rodata_1AA38, exc, (void*)&fn_1_2588C4);
}

template <class T>
struct Vec {
    u32 cap;    // 0x0
    u32 count;  // 0x4
    T* data;    // 0x8
};

template <class T>
static inline void Swap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

struct Elem60 {
    f32 m[16];      // 0x00
    u8 flag;        // 0x40
    f32 f[5];       // 0x44
    s32 a;          // 0x58
    s32 b;          // 0x5C
};

// Member-wise: the padding after flag is not copied.
static inline void Copy(Elem60* d, const Elem60* s) {
    for (int i = 0; i < 16; i++) {
        d->m[i] = s->m[i];
    }
    d->flag = s->flag;
    for (int j = 0; j < 5; j++) {
        d->f[j] = s->f[j];
    }
    d->a = s->a;
    d->b = s->b;
}

static inline void Construct(Elem60* d, const Elem60* s) {
    if (d != 0) {
        Copy(d, s);
    }
}

extern "C" void fn_1_2759A4(void* vec, int minus1);

extern "C" void fn_1_273AA4(void* list_, s32 n_, void* arg) {
    Vec<u32>* list = (Vec<u32>*)list_;
    u32 n = n_;
    if (n != 0) {
        if (n > 0x3FFFFFFF) {
            LengthError(lbl_1_rodata_1AA8C);
        }
        list->data = (u32*)fn_1_236CD0(n * 4, 0xE);
        u32 value = *(u32*)arg;
        list->count = n;
        list->cap = n;
        u32* p = list->data;
        for (u32 i = 0; i < n; i++) {
            p[i] = value;
        }
    }
}

extern "C" void fn_1_273BD4(void* list_, void* pos_, u32 n, void* value_) {
    Vec<Elem60>* list = (Vec<Elem60>*)list_;
    Elem60* pos = (Elem60*)pos_;
    Elem60* value = (Elem60*)value_;
    if (n == 0) {
        return;
    }
    if (n > 0x02AAAAAA || list->count > 0x02AAAAAA - n) {
        LengthError(lbl_1_rodata_1AA70);
    }
    u32 newSize = list->count + n;
    if (newSize <= list->cap) {
        Elem60* end = list->data + list->count;
        u32 tail = end - pos;
        const Elem60* src = value;
        if (n > tail) {
            Elem60* p = end;
            while (n > tail) {
                Construct(p, value);
                p++;
                n--;
                list->count++;
            }
            for (Elem60* q = pos; q < end; q++, p++) {
                Construct(p, q);
                list->count++;
            }
        } else {
            Elem60* p = end;
            for (Elem60* q = end - n; q < end; q++, p++) {
                Construct(p, q);
                list->count++;
            }
            Elem60* bound = end - (tail - n);
            if (value >= bound && value < end) {
                src = value + n;
            }
            for (Elem60* m = pos + (tail - n); m > pos;) {
                Copy(--end, --m);
            }
        }
        for (Elem60* d = pos; n != 0; n--, d++) {
            Copy(d, src);
        }
        return;
    }
    Vec<Elem60> tmp;
    tmp.cap = 0;
    tmp.count = 0;
    tmp.data = 0;
    u32 newCap = list->cap != 0 ? list->cap : 1;
    while (newSize > newCap) {
        if (newCap < 0x01555555) {
            newCap *= 2;
        } else {
            newCap = 0x02AAAAAA;
        }
    }
    Elem60* dst = (Elem60*)fn_1_236CD0(newCap * sizeof(Elem60), 0xE);
    tmp.cap = newCap;
    tmp.data = dst;
    Elem60* src = list->data;
    Elem60* oldEnd = list->data + list->count;
    for (; src < pos; src++, dst++) {
        Construct(dst, src);
        tmp.count++;
    }
    for (; n != 0; n--, dst++) {
        Construct(dst, value);
        tmp.count++;
    }
    for (; src < oldEnd; src++, dst++) {
        Construct(dst, src);
        tmp.count++;
    }
    if (&tmp != list) {
        Swap(tmp.cap, list->cap);
        Swap(tmp.data, list->data);
        Swap(tmp.count, list->count);
    }
    fn_1_2759A4(&tmp, -1);
}
