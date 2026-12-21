// REL unit .text 0x106454..0x106510 (game audio, hot): the timed one-shot
// driver of a sound-event track. The object (the +0xC38 / +0xC4C sub-objects
// of the race-HUD voice-cue driver, rel_5d6c8) holds an active flag, a timer
// that the frame delta advances, an index into a 12-byte record table and the
// record count. Each record is { f32 time, void* event, f32 f }. When the
// timer reaches the current record's time, a non-null event is played through
// fn_1_1031B8 (the audio manager in lbl_1_bss_43CDC, position posA, the
// caller's posB as the 4th argument, 0 as the 5th, f32 c = the caller's f and
// d = the record's f), the index advances, and the track deactivates after the
// last record.
//
// Offsets, calls and arguments were read from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_106454.s):
//   +0x00 u8  active
//   +0x04 f32 timer
//   +0x08 s32 index
//   +0x0C ptr records
//   +0x10 s32 count
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same loads, float compare,
// branch structure and call arguments as retail (audit clean). The only
// difference is the record address: retail loads the key with
// `lfsx f0,r3,r0` and computes `add r5,r3,r0` after the branch, MWCC shares
// the address computation with the key load and hoists the `add` above the
// compare (same 47 instructions, one reordering).

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

struct TrackRecord {
    f32 time;
    void* event;
    f32 f;
};

struct TrackObj {
    u8 active;
    f32 timer;
    s32 index;
    TrackRecord* records;
    s32 count;
};

extern "C" {
void fn_1_1031B8(void* mgr, void* event, f32* pos, void* a, s32 b, f32 c, f32 d);
}

extern void* lbl_1_bss_43CDC;

extern "C" void fn_1_106454(void* obj, f32* posA, f32* posB, f32 dt, f32 f) {
    TrackObj* self = (TrackObj*)obj;
    u8* base;
    TrackRecord* rec;

    if (self->active == 0) {
        return;
    }
    self->timer = self->timer + dt;
    base = (u8*)self->records;
    if (self->timer >= *(f32*)(base + self->index * 12)) {
        rec = (TrackRecord*)(base + self->index * 12);
        if (rec->event != 0) {
            fn_1_1031B8(lbl_1_bss_43CDC, rec->event, posA, posB, 0, f, rec->f);
        }
        self->index = self->index + 1;
        if (self->index >= self->count) {
            self->active = 0;
        }
    }
}
