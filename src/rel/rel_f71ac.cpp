// REL unit .text 0xF71AC..0xF75C8 (carved from auto/tu_0f71ac).
//
// fn_1_F71AC is the registration callback fn_1_901C stores (fn_1_F7710 passes
// it with the destructor fn_1_F75C8). It builds two 0x10-byte nodes: each node
// takes the next object out of self+0x10's list, keeps it only if
// fn_8005A5AC says it is of the wanted class, takes the next element of that
// object's +0x14 list (same class filter, global counter
// lbl_1_bss_3E658), and holds it in node+0xC with a refcount.
// The first node's payload +8 is filed in lbl_1_bss_F20 at the slot
// lbl_1_data_1B3C; the second at lbl_1_data_1B2C[idx]. The second node itself
// goes to lbl_1_bss_1520[idx][count], its +0 word is patched from
// lbl_1_bss_F20, its +4 word is the file name of that pointer, and
// lbl_1_bss_2120[idx][count] gets the destructor fn_1_F75C8 before the count
// advances. It finally releases self and returns the first node, whose +0/+4
// words the caller (fn_1_9214) overwrites with the file path and name.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

struct ObjList {
    char pad0[0x10];
    struct Obj** items;  // +0x10
};

struct Obj {
    void* field0;        // +0x00
    int refs;            // +0x04
    int field8;          // +0x08
    struct Obj* fieldC;  // +0x0C
    struct Obj** slot10; // +0x10
    ObjList* list14;     // +0x14
};

struct Node {
    void* ptr;   // +0x00
    char* name;  // +0x04
    int tag;     // +0x08
    Obj* obj;    // +0x0C
};

extern "C" {
extern void* lbl_802336B8;
extern void* lbl_802425E8;
extern int lbl_1_data_1B38;
extern int lbl_1_data_1B3C;
extern int lbl_1_data_1B2C[];
extern int lbl_1_bss_F20[][128];
extern Node* lbl_1_bss_1520[][128];
extern int lbl_1_bss_2120[][128];
extern int lbl_1_bss_3E658;

void* fn_1_8D8C(int size);
void fn_800590E4(void*);
int fn_8005A5AC(void*, void*);
char* fn_1_91A8(char*);
void fn_1_F75C8();

static inline void release(Obj* o) {
    if (o != 0) {
        o->refs--;
        if ((o->refs & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

static Node* make_node(Obj* self) {
    Node* n = (Node*)fn_1_8D8C(0x10);
    if (n == 0)
        return 0;
    n->tag = 0x46444943;
    n->obj = 0;
    Obj* o = *self->slot10;
    if (o != 0 && !fn_8005A5AC(o, lbl_802336B8))
        o = 0;
    if (o != 0)
        o->refs++;
    int index = lbl_1_bss_3E658;
    lbl_1_bss_3E658 = index + 1;
    Obj* v = o->list14->items[index];
    if (v != 0 && !fn_8005A5AC(v, lbl_802425E8))
        v = 0;
    if (v != 0)
        v->refs++;
    release(n->obj);
    n->obj = v;
    release(o);
    return n;
}

void* fn_1_F71AC(Obj* self) {
    Node* a = make_node(self);
    if (a != 0)
        lbl_1_bss_F20[lbl_1_data_1B38][lbl_1_data_1B3C] = a->obj->field8;

    Node* b = make_node(self);
    if (b != 0)
        lbl_1_bss_F20[lbl_1_data_1B38][lbl_1_data_1B2C[lbl_1_data_1B38]] = b->obj->field8;

    lbl_1_bss_1520[lbl_1_data_1B38][lbl_1_data_1B2C[lbl_1_data_1B38]] = b;
    lbl_1_bss_1520[lbl_1_data_1B38][lbl_1_data_1B2C[lbl_1_data_1B38]]->ptr =
        (void*)lbl_1_bss_F20[lbl_1_data_1B38][lbl_1_data_1B2C[lbl_1_data_1B38]];
    char* name = fn_1_91A8(
        (char*)lbl_1_bss_1520[lbl_1_data_1B38][lbl_1_data_1B2C[lbl_1_data_1B38]]->ptr);
    lbl_1_bss_1520[lbl_1_data_1B38][lbl_1_data_1B2C[lbl_1_data_1B38]]->name = name;
    lbl_1_bss_2120[lbl_1_data_1B38][lbl_1_data_1B2C[lbl_1_data_1B38]] = (int)fn_1_F75C8;
    lbl_1_data_1B2C[lbl_1_data_1B38]++;

    release(self);
    return a;
}
} // extern "C"
