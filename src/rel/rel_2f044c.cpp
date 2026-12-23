// main_rel unit .text 0x2F044C-0x2F06EC: ray/triangle intersection
// (Moller-Trumbore).

extern "C" {
extern const float lbl_1_rodata_26758;  // 0.0001f
extern const float lbl_1_rodata_2675C;  // -0.0001f
extern const float lbl_1_rodata_26760;  // 1.0f
extern const float lbl_1_rodata_26764;  // 0.0f
}

// Writes distance t and barycentrics (u, v). With cull set, back faces
// (negative determinant) are rejected.
extern "C" int fn_1_2F044C(float* t, float* u, float* v, const float* orig,
                           const float* dir, const float* v0, const float* v1,
                           const float* v2, bool cull) {
    float e1x = v1[0] - v0[0];
    float e1y = v1[1] - v0[1];
    float e1z = v1[2] - v0[2];
    float e2x = v2[0] - v0[0];
    float e2y = v2[1] - v0[1];
    float e2z = v2[2] - v0[2];
    float px = dir[1] * e2z - dir[2] * e2y;
    float py = dir[2] * e2x - dir[0] * e2z;
    float pz = dir[0] * e2y - dir[1] * e2x;
    float det = e1x * px + e1y * py + e1z * pz;
    if (cull) {
        if (det < lbl_1_rodata_26758) {
            return 0;
        }
    } else if (det > lbl_1_rodata_2675C && det < lbl_1_rodata_26758) {
        return 0;
    }
    float inv = lbl_1_rodata_26760 / det;
    float tx = orig[0] - v0[0];
    float ty = orig[1] - v0[1];
    float tz = orig[2] - v0[2];
    if (cull) {
        *u = tx * px + ty * py + tz * pz;
        if (*u < lbl_1_rodata_26764 || *u > det) {
            return 0;
        }
        float qx = ty * e1z - tz * e1y;
        float qy = tz * e1x - tx * e1z;
        float qz = tx * e1y - ty * e1x;
        *v = dir[0] * qx + dir[1] * qy + dir[2] * qz;
        if (*v < lbl_1_rodata_26764 || *u + *v > det) {
            return 0;
        }
        *t = e2x * qx + e2y * qy + e2z * qz;
        *t *= inv;
        *u *= inv;
        *v *= inv;
    } else {
        *u = inv * (tx * px + ty * py + tz * pz);
        if (*u < lbl_1_rodata_26764 || *u > lbl_1_rodata_26760) {
            return 0;
        }
        float qx = ty * e1z - tz * e1y;
        float qy = tz * e1x - tx * e1z;
        float qz = tx * e1y - ty * e1x;
        *v = inv * (dir[0] * qx + dir[1] * qy + dir[2] * qz);
        if (*v < lbl_1_rodata_26764 || *u + *v > lbl_1_rodata_26760) {
            return 0;
        }
        *t = inv * (e2x * qx + e2y * qy + e2z * qz);
    }
    return 1;
}
