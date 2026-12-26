//@ reference: fn_1_23D2FC
// fills a 16-byte local through ${s1} and copies its first word to the
// caller's slot (3 more copies).
#include "rel/twins.h"

extern "C" void ${s1}(void* out, u32 a, u32 b, u32 c, u32 d);

extern "C" void ${name}(u32* self, u32 a, u32 b, u32 c, u32 d) {
    u32 tmp[4];
    ${s1}(tmp, a, b, c, d);
    self[0] = tmp[0];
}
