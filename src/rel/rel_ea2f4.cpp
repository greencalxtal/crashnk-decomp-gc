// REL unit .text 0xEA2F4..0xEA724: HUD attribute parsers (text to int, float,
// vectors and colours). Names are placeholders.

extern "C" {
int sscanf(const char* str, const char* format, ...);
int strcmp(const char* a, const char* b);
char* strncpy(char* dst, const char* src, unsigned long n);
}

struct HudAttr {
    char pad0[8];       // 0x00
    char name[0x14];    // 0x08
    int player;         // 0x1C
};

struct HudVec2 {
    float x, y;
};

struct HudVec3 {
    float x, y, z;
};

struct HudColor {
    float r, g, b, a;
    void set(float nr, float ng, float nb, float na) {
        r = nr;
        g = ng;
        b = nb;
        a = na;
    }
};

extern "C" void fn_1_EA2F4(HudAttr* self, const char* key, const char* value) {
    int player;
    if (strcmp(key, "player") == 0 && sscanf(value, "%d", &player) == 1) {
        self->player = player;
    }
}

extern "C" void fn_1_EA36C(HudAttr* self, const char* name) {
    strncpy(self->name, name, 0x14);
}

extern "C" int fn_1_EA394(const char* text, int* out) {
    int v;
    if (sscanf(text, "%d", &v) == 1) {
        *out = v;
        return 1;
    }
    return 0;
}

extern "C" int fn_1_EA3EC(const char* text, float* out) {
    float v;
    if (sscanf(text, "%f", &v) == 1) {
        *out = v;
        return 1;
    }
    return 0;
}

extern "C" int fn_1_EA444(const char* text, HudVec2* out) {
    float v[2];
    if (sscanf(text, "%f %f", &v[0], &v[1]) == 2) {
        out->x = v[0];
        out->y = v[1];
        return 1;
    }
    return 0;
}

extern "C" int fn_1_EA4AC(const char* text, HudVec3* out) {
    float v[3];
    if (sscanf(text, "%f %f", &v[0], &v[1]) == 2) {
        v[2] = 0.0f;
        out->x = v[0];
        out->y = v[1];
        out->z = v[2];
        return 1;
    }
    return 0;
}

extern "C" int fn_1_EA52C(const char* text, HudVec3* out) {
    float v[3];
    if (sscanf(text, "%f %f %f", &v[0], &v[1], &v[2]) == 3) {
        out->x = v[0];
        out->y = v[1];
        out->z = v[2];
        return 1;
    }
    return 0;
}

extern "C" int fn_1_EA59C(const char* text, HudColor* out) {
    int c[4];
    if (sscanf(text, "%d %d %d %d", &c[0], &c[1], &c[2], &c[3]) == 4) {
        out->set(c[0] / 255.0f, c[1] / 255.0f, c[2] / 255.0f, c[3] / 255.0f);
        return 1;
    }
    return 0;
}

extern "C" int fn_1_EA698(const char* text, unsigned long* out) {
    int c[4];
    if (sscanf(text, "%d %d %d %d", &c[0], &c[1], &c[2], &c[3]) == 4) {
        *out = (c[3] << 24) | (c[2] << 16) | (c[1] << 8) | c[0];
        return 1;
    }
    return 0;
}
