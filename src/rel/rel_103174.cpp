// REL unit .text 0x103174..0x1032D0 (carved from auto/tu_103174).
//
// fn_1_103174 stops the audio manager; fn_1_1031B8 starts a named event and
// returns a handle (bank index in the high 16 bits, voice in the low 16) or
// -1. While paused (+0x2F8) only "hud:pause" and "ui:" events play.

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef float f32;

struct AudioMgr {
    char pad000[0x2AC];
    void** banks; // 0x2AC
    char pad2B0[0x48];
    u8 paused; // 0x2F8
};

extern "C" {
extern char lbl_1_data_15ACC[];
extern char lbl_1_data_15AD8[];

char* strstr(const char*, const char*);
void fn_1_104860(AudioMgr*);
void fn_1_1058FC(AudioMgr*);
void fn_1_105ACC(AudioMgr*);
void fn_1_105C30(AudioMgr*);
s16 fn_1_105D24(AudioMgr*, const char*);
s16 fn_1_106B00(void* bank, f32* pos, s32 a, s32 b, f32 c, f32 d);

void fn_1_103174(AudioMgr* self) {
    fn_1_105ACC(self);
    fn_1_105C30(self);
    fn_1_1058FC(self);
    fn_1_104860(self);
}

s32 fn_1_1031B8(AudioMgr* self, const char* event, f32* pos, s32 a, s32 b, f32 c, f32 d) {
    s16 bank = 0;
    s16 voice = 0;

    if (self->paused != 0 && strstr(event, lbl_1_data_15ACC) == 0 &&
        strstr(event, lbl_1_data_15AD8) == 0)
        return -1;
    bank = fn_1_105D24(self, event);
    if (bank == -1)
        return -1;
    voice = fn_1_106B00(self->banks[bank], pos, a, b, c, d);
    if (voice == -1)
        return -1;
    return (bank << 16) | (u16)voice;
}
} // extern "C"
