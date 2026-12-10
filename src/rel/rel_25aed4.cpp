// REL unit .text 0x25AED4..0x25AF34: frees a binary tree.
//
// The two children are freed recursively (the root pointer is passed through
// unchanged) and then the node itself is released. `#pragma auto_inline off`
// keeps mwcc from unrolling the recursion: retail calls itself directly.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma auto_inline off

struct Node {
    Node* left;     // 0x00
    Node* right;    // 0x04
};

extern "C" void fn_1_236D24(Node* node);

extern "C" void fn_1_25AED4(void* self, Node* node) {
    if (node->left) {
        fn_1_25AED4(self, node->left);
    }
    if (node->right) {
        fn_1_25AED4(self, node->right);
    }
    fn_1_236D24(node);
}
