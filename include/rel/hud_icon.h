#ifndef REL_HUD_ICON_H
#define REL_HUD_ICON_H

// "SimpleIcon" HUD element as created by fn_1_E56D0: vptr at +4. Method
// names are placeholders; only the vtable offsets are verified.
class HudIcon {
public:
    void* owner;                                        // 0x00
    virtual void v08();
    virtual void set(const char* name, const char* value); // 0x0C
    virtual void init(void* mgr);                       // 0x10
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void setImage(void* image);                 // 0x28
    virtual void show(int on);                          // 0x2C
};

extern "C" void* lbl_1_bss_3AEC0;    // HUD manager
extern "C" char lbl_1_data_156C8[];  // "SimpleIcon"
extern "C" char lbl_1_data_13500[];  // base element vtable
extern "C" HudIcon* fn_1_E56D0(void* mgr, const char* name);

// Common head of the HUD elements built in this range.
struct HudElem {
    void* owner;    // 0x00
    void* vt;       // 0x04
    unsigned char b08;
    unsigned char pad09[0x13];
    int w1C;        // 0x1C
};

struct Markers : HudElem {
    HudIcon* icons[7];  // 0x20
    HudIcon* leads[7];  // 0x3C
    float hotPoint[2];  // 0x58
    float leadOffset[3]; // 0x60
    float zOffset;      // 0x6C
    bool teamOnly;      // 0x70
    float maxDistance;  // 0x74
};

// Inlined base constructors: retail keeps separate copies of `this`.
static inline void hudElemClear(HudElem* e) {
    e->b08 = 0;
    e->w1C = 0;
}

static inline void hudElemCtor(HudElem* e) {
    e->vt = lbl_1_data_13500;
    hudElemClear(e);
}

#endif
