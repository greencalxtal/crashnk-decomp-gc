// REL unit .text 0x10476C..0x104860 (game audio): release one of the driver's
// two voice paths. Equivalent C, not matching. Names are local placeholders.
//
// The driver is addressed by byte offsets (retail 0x294 host, 0x2A8 ring,
// 0x2D8 enable, 0x2F0 counter, 0x2FB flag); the host's handle is
// host+0x1C -> +0x10 -> +0x0 (three dependent loads, in that order).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

#define AT(p, off, T) (*(T*)((u8*)(p) + (off)))

extern "C" {
extern s32 lbl_1_bss_48BE0;

u8 fn_1_13B7E8(s32 handle);
void fn_1_214160(void* handle);
void fn_1_2140C4(void* handle, void* arg);
void fn_1_21423C(void* handle);
}

extern "C" {

static void* hostHandle(void* host) {
    void* sub = AT(host, 0x1C, void*);
    void* leaf = AT(sub, 0x10, void*);
    return AT(leaf, 0x0, void*);
}

void fn_1_10476C(void* self) {
    if (AT(self, 0x2D8, void*) != 0) {
        void* host = AT(self, 0x294, void*);
        if (AT(host, 0x8, u32) & 2) {
            if (AT(self, 0x2FB, u8) == 0) {
                AT(self, 0x2FB, u8) = fn_1_13B7E8(lbl_1_bss_48BE0);
            }
            void* handle = hostHandle(host);
            if (!(AT(handle, 0x8, u32) & 2)) {
                fn_1_214160(handle);
                fn_1_2140C4(handle, AT(self, 0x2D8, void*));
                fn_1_21423C(handle);
            }
        } else {
            // push the word at .data 0x15AF4 (zero) into the voice ring at self+0x2A8
            u8* ring = AT(self, 0x2A8, u8*);
            u32* data = AT(ring, 0x4, u32*);
            u32 head = AT(ring, 0x10, u32);
            data[head] = 0;
            AT(ring, 0x10, u32) = (head + 1) % AT(ring, 0x8, u32);
        }
        AT(self, 0x2F0, s32) = 0;
    }
}

} // extern "C"
