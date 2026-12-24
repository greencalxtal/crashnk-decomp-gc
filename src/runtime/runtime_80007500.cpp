// Tail of the CodeWarrior NMWException.cp, .text 0x80007500..0x80007598: the
// std::terminate / std::unexpected handlers. Functions are listed last-to-first
// (-inline auto,deferred reverses them); duhandler inlines terminate.

typedef void (*Handler)(void);

extern "C" {
void abort(void);

void fn_80007578(void);
void fn_80007550(void);
void fn_80007528(void);
void fn_80007500(void);

Handler lbl_80297318 = fn_80007578;  // std::thandler
Handler lbl_8029731C = fn_80007550;  // std::uhandler
}

// Default terminate handler.
extern "C" void fn_80007578(void) {
    abort();
}

// Default unexpected handler.
extern "C" void fn_80007550(void) {
    fn_80007528();
}

// std::terminate
extern "C" void fn_80007528(void) {
    lbl_80297318();
}

// std::unexpected
extern "C" void fn_80007500(void) {
    lbl_8029731C();
}
