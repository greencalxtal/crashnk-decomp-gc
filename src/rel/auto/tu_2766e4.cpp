// main_rel unit .text 0x2766E4-0x277164: median-of-3, the two Hoare partitions
// and the selection sort used by the introsort in fn_1_2734DC, then a
// map::operator[] with a 64-bit key.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef signed long long s64;

struct Elem {
    s32 key;    // 0x0
    s32 val;    // 0x4
};

struct Bound {
    u8 flag;      // 0x0
    Elem* pivot;  // 0x4
};

// Sort order: (key << 32) plus the sign-extended val.
static inline s64 K(const Elem* e) {
    return (s64)(((unsigned long long)(u32)e->key << 32)) + (s64)e->val;
}

static inline void Swap(Elem* a, Elem* b) {
    Elem t = *a;
    *a = *b;
    *b = t;
}

extern "C" void fn_1_2766E4(Elem* a, Elem* b, Elem* c) {
    u8 ac = K(a) <= K(c);
    u8 cb = K(c) <= K(b);
    if (ac && cb) {
        return;
    }
    if (!ac && !cb) {
        Swap(a, b);
        return;
    }
    if (K(b) < K(a)) {
        Swap(a, b);
    }
    if (ac) {
        Swap(b, c);
    } else {
        Swap(a, c);
    }
}

// Partition: elements below the pivot go left.
static inline bool Left276858(const Elem* e, const Bound* key) {
    return K(e) < K(key->pivot);
}

extern "C" void* fn_1_276858(Elem* first, Elem* last, void* key_) {
    Bound* key = (Bound*)key_;
    Elem* i = first;
    if (first == last) {
        return i;
    }
    Elem* j = last - 1;
    u8 headLeft = Left276858(i, key);
    u8 tailRight = !Left276858(j, key);
    if (headLeft && tailRight) {
        i++;
    } else {
        if (tailRight) {
            if (i == j) {
                return i;
            }
            do {
                j--;
            } while (i != j && !Left276858(j, key));
            if (i == j) {
                return i;
            }
        } else if (headLeft) {
            Elem* end = j + 1;
            i++;
            while (i != end && Left276858(i, key)) {
                i++;
            }
            if (i == j + 1) {
                return i;
            }
        }
        Swap(i, j);
        i++;
    }
    for (;;) {
        while (Left276858(i, key)) {
            i++;
        }
        do {
            j--;
        } while (!Left276858(j, key));
        if (i >= j) {
            return i;
        }
        Swap(i, j);
        i++;
    }
}

// Partition: elements not above the pivot go left.
static inline bool Left276BF4(const Elem* e, const Bound* key) {
    return !(K(key->pivot) < K(e));
}

extern "C" void* fn_1_276BF4(Elem* first, Elem* last, void* key_) {
    Bound* key = (Bound*)key_;
    Elem* i = first;
    if (first == last) {
        return i;
    }
    Elem* j = last - 1;
    u8 headLeft = Left276BF4(i, key);
    u8 tailRight = !Left276BF4(j, key);
    if (headLeft && tailRight) {
        i++;
    } else {
        if (tailRight) {
            if (i == j) {
                return i;
            }
            do {
                j--;
            } while (i != j && !Left276BF4(j, key));
            if (i == j) {
                return i;
            }
        } else if (headLeft) {
            Elem* end = j + 1;
            i++;
            while (i != end && Left276BF4(i, key)) {
                i++;
            }
            if (i == j + 1) {
                return i;
            }
        }
        Swap(i, j);
        i++;
    }
    for (;;) {
        while (Left276BF4(i, key)) {
            i++;
        }
        do {
            j--;
        } while (!Left276BF4(j, key));
        if (i >= j) {
            return i;
        }
        Swap(i, j);
        i++;
    }
}

extern "C" void fn_1_276FA8(Elem* first, Elem* last) {
    if (first == last) {
        return;
    }
    for (Elem* i = first; i < last - 1; i++) {
        Elem* min = i;
        if (i != last) {
            for (Elem* k = i + 1; k != last; k++) {
                if (K(k) < K(min)) {
                    min = k;
                }
            }
        }
        if (min != i) {
            Swap(min, i);
        }
    }
}

struct MapNode {
    MapNode* left;    // 0x00
    MapNode* right;   // 0x04
    u32 parent;       // 0x08
    u32 pad;          // 0x0C
    s32 keyHi;        // 0x10
    u32 keyLo;        // 0x14
    u32 value;        // 0x18
};

struct Map {
    u32 count;        // 0x0
    MapNode* root;    // 0x4: the header node starts here
};

struct Key64 {
    s32 hi;
    u32 lo;
};

struct Pair {
    Key64 key;
    u32 value;
};

extern u32 lbl_1_data_362E0;

extern "C" char* fn_1_27A19C(void* tree, char* parent, u8 dir, u8 isLeftmost,
                             char* value);

static inline s64 Make(s32 hi, u32 lo) {
    return (s64)(((unsigned long long)(u32)hi << 32) | lo);
}

extern "C" void* fn_1_277074(void* map_, void* key_) {
    Map* map = (Map*)map_;
    Key64* key = (Key64*)key_;
    MapNode* parent = (MapNode*)&map->root;
    MapNode* node = map->root;
    MapNode* found = 0;
    u8 wentLeft = 1;
    u8 leftmost = 1;
    while (node != 0) {
        parent = node;
        if (Make(key->hi, key->lo) < Make(node->keyHi, node->keyLo)) {
            node = node->left;
            wentLeft = 1;
        } else {
            found = node;
            node = node->right;
            wentLeft = 0;
            leftmost = 0;
        }
    }
    if (found == 0 ||
        Make(found->keyHi, found->keyLo) < Make(key->hi, key->lo)) {
        Pair pair;
        pair.key = *key;
        pair.value = lbl_1_data_362E0;
        return fn_1_27A19C(map, (char*)parent, wentLeft, leftmost,
                           (char*)&pair) + 0x10;
    }
    return &found->keyHi;
}
