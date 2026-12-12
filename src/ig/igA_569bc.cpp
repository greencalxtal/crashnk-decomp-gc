// Engine unit .text 0x800569BC..0x80056AE8: size accounting of a tree node's
// children. fn_80056A68 returns the total size of a subtree (1 plus every
// child) and fn_800569BC descends to the child that holds a target offset.
#include "ig/ig_object.h"

#pragma auto_inline off

// Children list: element array at +8, element count at +0xC.
struct Children {
    igU8 _00[8];
    void** _08;
    igS32 _0C;
};

// The node: the children list is at +0x34.
struct Node {
    igU8 _00[0x34];
    Children* _34;
};

extern "C" igS32 fn_80056A68(Node* self);

extern "C" Node* fn_800569BC(Node* self, igS32 target) {
    if (!target)
        return self;
    Children* children = self->_34;
    if (!children)
        return 0;
    igS32 count = children->_0C;
    igS32 start = 1;
    for (igS32 i = 0; i < count; i++) {
        Node* child = (Node*)children->_08[i];
        igS32 size = fn_80056A68(child);
        if (start + size > target)
            return fn_800569BC(child, target - start);
        start += size;
    }
    return 0;
}

extern "C" igS32 fn_80056A68(Node* self) {
    Children* children = self->_34;
    if (!children)
        return 1;
    igS32 count = children->_0C;
    igS32 size = 1;
    for (igS32 i = 0; i < count; i++)
        size += fn_80056A68((Node*)children->_08[i]);
    return size;
}
