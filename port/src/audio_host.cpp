// port/src/audio_host.cpp - silent AI/AX/MIX/OS sound calls the engine boot makes.
// Nothing is mixed or played; voices are handed out from one static pool so
// the stream code can dereference them.
//
// shortcut: silent, no mixer (AI/AX/MIX/reverb are no-ops) and voices are never
// recycled, so the 65th request gets none; upgrade when the port gets a mixer
#include "ig/ig_object.h"

// dolphin/ax.h, which the port's include overlay does not carry: only the size matters here.
struct AXVPB {
    igU8 bytes[0x224];
} __attribute__((aligned(8)));

static AXVPB g_voice_pool[64];
static igU32 g_voice_next;

extern "C" {

void AIInit(igU8* stack) { (void)stack; }

void fn_80177E28(void) {}

void MIXInit(void) {}

void MIXSetSoundMode(igU32 mode) { (void)mode; }

void AXRegisterCallback(void (*callback)()) { (void)callback; }

void AXSetCompressor(igU32 on) { (void)on; }

void AXSetMode(igU32 mode) { (void)mode; }

igU32 OSGetSoundMode(void) { return 1; }

void fn_80193C8C(void (*alloc)(), void (*free)()) { (void)alloc; (void)free; }

void AXFXReverbHiInitDpl2(void* reverb) { (void)reverb; }

void AXRegisterAuxACallback(void (*callback)(void*, void*), void* context) {
    (void)callback;
    (void)context;
}

AXVPB* AXAcquireVoice(igU32 priority, void (*callback)(void*), igU32 userContext) {
    (void)priority;
    (void)callback;
    (void)userContext;
    if (g_voice_next >= sizeof(g_voice_pool) / sizeof(g_voice_pool[0])) {
        return 0;
    }
    return &g_voice_pool[g_voice_next++];
}

}  // extern "C"
