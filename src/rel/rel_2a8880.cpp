// REL unit .text 0x2A8880..0x2A88B0: three identical vector element
// accessors (&data[i], data at +8, 4-byte elements), one per element type.

struct VecA { int cap; int size; int* data; };
struct VecB { int cap; int size; float* data; };
struct VecC { int cap; int size; void** data; };

extern "C" int* fn_1_2A8880(VecA* v, int i) { return &v->data[i]; }
extern "C" float* fn_1_2A8890(VecB* v, int i) { return &v->data[i]; }
extern "C" void** fn_1_2A88A0(VecC* v, int i) { return &v->data[i]; }
