// main_rel unit .text 0x275578-0x2759A4: std::vector erase(pos) and reserve for
// 12-byte elements, fill-constructor for 16-byte elements.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1AA38[];
extern char lbl_1_rodata_1AA8C[];
extern char lbl_1_rodata_1AAA0[];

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

struct Elem12 {
    f32 x, y;   // 0x0
    s32 z;      // 0x8
};

struct Elem16 {
    f32 v[4];
};

extern "C" void fn_1_263718(void* vec, int minus1);

extern "C" char* fn_1_275578(void* list_, char* elem_) {
    Vec<Elem12>* list = (Vec<Elem12>*)list_;
    Elem12* elem = (Elem12*)elem_;
    Elem12* end = list->data + list->count;
    if ((end - elem) - 1 != 0) {
        Elem12* d = elem;
        for (Elem12* s = elem + 1; s < end; s++, d++) {
            *d = *s;
        }
    }
    list->count--;
    return elem_;
}

extern "C" void fn_1_2756E8(void* self, s32 n_) {
    Vec<Elem12>* list = (Vec<Elem12>*)self;
    u32 n = n_;
    if (n <= list->cap) {
        return;
    }
    if (n > 0x15555555) {
        LengthError(lbl_1_rodata_1AAA0);
    }
    Vec<Elem12> tmp;
    tmp.cap = 0;
    tmp.count = 0;
    tmp.data = 0;
    Elem12* dst = (Elem12*)fn_1_236CD0(n * sizeof(Elem12), 0xE);
    tmp.cap = n;
    tmp.data = dst;
    Elem12* src = list->data;
    Elem12* end = list->data + list->count;
    for (; src < end; src++, dst++) {
        if (dst != 0) {
            *dst = *src;
        }
        tmp.count++;
    }
    if (&tmp != list) {
        Swap(tmp.cap, list->cap);
        Swap(tmp.data, list->data);
        Swap(tmp.count, list->count);
    }
    fn_1_263718(&tmp, -1);
}

extern "C" void fn_1_275874(void* list_, s32 n_, void* value_) {
    Vec<Elem16>* list = (Vec<Elem16>*)list_;
    Elem16* value = (Elem16*)value_;
    u32 n = n_;
    if (n == 0) {
        return;
    }
    if (n > 0x0FFFFFFF) {
        LengthError(lbl_1_rodata_1AA8C);
    }
    list->data = (Elem16*)fn_1_236CD0(n * sizeof(Elem16), 0xE);
    list->cap = n;
    Elem16* p = list->data;
    Elem16* end = p + n;
    for (; p < end; p++) {
        if (p != 0) {
            *p = *value;
        }
        list->count++;
    }
}
