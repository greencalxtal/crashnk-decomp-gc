#ifndef IG_EVENT_DISPATCH_H
#define IG_EVENT_DISPATCH_H

// Dispatcher that forwards an event to each of its receivers until one returns
// true (.text 0x80146598..0x80147320). Method names are the vtable offsets.
#include "ig/ig_twins.h"

struct IgReceiver {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C();
    virtual bool v50(void* a, int down);
    virtual bool v54(float x, float y);
    virtual bool v58(void* a, int down);
    virtual bool v5C(int index, void* a, float x, float y);
    virtual bool v60(int index, void* a, int down);
    virtual bool v64(int index, void* a, float v);
    virtual bool v68(int index, void* a, float v);
    virtual bool v6C(int index, void* a, float v);
    virtual bool v70(int index, int down);
    virtual bool v74(void* a, void* b);
    virtual bool v78(void* a, void* b);
    virtual bool v7C();
};

template <class T>
struct IgPtrList {
    char _00[8];
    int count; // +0x08
    int _0C;
    T* data;   // +0x10
};

struct IgReceiverSet {
    char _00[8];
    IgPtrList<IgReceiver*>* list; // +0x08
};

struct IgKeySet {
    char _00[8];
    IgPtrList<void*>* list; // +0x08
};

struct IgDispatcher {
    char _00[0xC];
    IgReceiverSet* receivers; // +0x0C
    IgKeySet* keys;           // +0x10

    // Position of `key` in the key list, or -1.
    int indexOf(void* const& key) {
        IgPtrList<void*>* l = keys->list;
        int n = l->count;
        for (int i = 0; i < n; i++) {
            if (key == l->data[i])
                return i;
        }
        return -1;
    }
};

// Calls CALL on each receiver `r` of SELF, stopping at the first true.
#define IG_DISPATCH(SELF, CALL)                               \
    {                                                         \
        int count = (SELF)->receivers->list->count;           \
        for (int i = 0; i < count; i++) {                     \
            IgReceiver* r = (SELF)->receivers->list->data[i]; \
            if (r->CALL)                                      \
                break;                                        \
        }                                                     \
    }

#endif
