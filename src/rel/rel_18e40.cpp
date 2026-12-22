// REL unit .text 0x18E40..0x18F78 (Camera): replaces a matrix's up row.
//
// Retail bug, kept: the cross products that should rebuild the right and
// forward rows are written to temporaries, so only the up row changes.

typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Vec4 {
    f32 x, y, z, w;

    // Access through a cast keeps the temporaries in memory, as retail does.
    f32& operator[](int i) { return ((f32*)this)[i]; }
    const f32& operator[](int i) const { return ((const f32*)this)[i]; }

    void Set(f32 ax, f32 ay, f32 az, f32 aw) {
        (*this)[0] = ax;
        (*this)[1] = ay;
        (*this)[2] = az;
        (*this)[3] = aw;
    }
    Vec4& operator=(const Vec4& o) {
        (*this)[0] = o[0];
        (*this)[1] = o[1];
        (*this)[2] = o[2];
        (*this)[3] = o[3];
        return *this;
    }
};

struct Mat4 {
    Vec4 row[4];
};

extern "C" {
void fn_800AE024(Vec4* a, const Vec4* b); // a = a x b
}

// `row` was meant to receive a x up; it is only a copy of the matrix row.
static inline void CrossUp(Mat4* m, int a, int target) {
    Vec4 up;
    Vec4 cross;
    Vec4 row;
    f32 tw, tz, ty, tx; // declaration order sets the registers
    f32 x, y, z, w;
    x = m->row[a].x;
    y = m->row[a].y;
    z = m->row[a].z;
    w = m->row[a].w;
    tx = m->row[target].x;
    ty = m->row[target].y;
    tz = m->row[target].z;
    tw = m->row[target].w;
    row.Set(x, y, z, w);
    row.Set(tx, ty, tz, tw);
    up = m->row[1];
    cross.Set(x, y, z, w);
    fn_800AE024(&cross, &up);
}

extern "C" void fn_1_18E40(Mat4* m, const Vec3* up) {
    m->row[1].x = up->x;
    m->row[1].y = up->y;
    m->row[1].z = up->z;
    CrossUp(m, 0, 2);
    CrossUp(m, 2, 0);
}
