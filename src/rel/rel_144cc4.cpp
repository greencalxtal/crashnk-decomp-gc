// REL unit .text 0x144CC4..0x144D44: joins a directory name and a file name.
// Equivalent. self's vtable pointer is at +0x4. Slot 0x10 gets the buffer
// and its size; slot 0x14 gets the tail after the appended '/', plus the
// caller's last argument (r7).

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern "C" {
unsigned long strlen(const char *);
}

extern "C" s32 fn_1_144CC4(void *self, char *buf, u32 size, u32 unused, u32 a4) {
    (void)unused;  // r6 on entry is not read; the first slot takes only three args
    void *vt = *(void **)((u8 *)self + 0x4);
    typedef void (*Fill)(void *, char *, u32);
    typedef s32 (*Tail)(void *, char *, u32, u32);
    ((Fill)(*(void **)((u8 *)vt + 0x10)))(self, buf, size);
    u32 n = (u32)strlen(buf);
    buf[n] = '/';
    n += 1;
    return ((Tail)(*(void **)((u8 *)vt + 0x14)))(self, buf + n, size - n, a4);
}
