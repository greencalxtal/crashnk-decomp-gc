// CRI SFX handle accessor (.text 0x801AE604..0x801AE61C).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.
extern "C" {

// Returns the word at +8 of the handle, or 0 for a null handle.
void* fn_801AE604(char* p) {
    if (p == 0) {
        return 0;
    }
    return *(void**)(p + 8);
}

}
