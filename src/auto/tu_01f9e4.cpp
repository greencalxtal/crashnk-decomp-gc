// REL unit .text 0x1F9E4..0x1FDFC: target search of the target camera.
// fn_1_1F9E4 tells whether a kart can be watched from, fn_1_1FC10 picks the
// nearest one, fn_1_1FCF4 checks that the current one still can.
// Names are local placeholders: only offsets and call targets are verified.

#include "target_cam.h"

#pragma pool_data off

extern "C" u8 fn_1_1F9E4(TargetCam* self, Player* player, Player* other, f32* outDist) {
    if (!other || player == other) {
        return 0;
    }
    if (other->state->f9B) {
        return 0;
    }
    if (other->state->f34) {
        return 0;
    }
    if (player->state->f30 || other->state->f30) {
        return 0;
    }
    Mtx own;
    fn_800A66FC(&own);
    fn_1_59DE8(player, &own);
    Vec3 ownPos;
    const Vec3& a = own.getPos();
    ownPos.set(a.x, a.y, a.z);
    Mtx m;
    fn_800A66FC(&m);
    fn_1_59DE8(other, &m);
    Vec3 otherPos;
    const Vec3& b = m.getPos();
    otherPos.set(b.x, b.y, b.z);
    Vec3 diff = ownPos;
    diff -= otherPos;
    f32 dist = length(diff);
    if (dist > self->params->maxDist || dist < self->params->minDist) {
        return 0;
    }
    if (outDist) {
        *outDist = dist;
    }
    return 1;
}

extern "C" Player* fn_1_1FC10(TargetCam* self, Player* player) {
    f32 best = self->params->maxDist;
    Player* found = 0;
    u32 list = lbl_1_bss_14254;
    ListIt it;
    it = fn_1_E340(list);
    while (it != fn_1_1F9D8(list)) {
        Player* other = it.node->player;
        f32 dist;
        if (fn_1_1F9E4(self, player, other, &dist) && dist < best) {
            best = dist;
            found = other;
        }
        it.next();
    }
    return found;
}

extern "C" u8 fn_1_1FCF4(TargetCam* self) {
    Player* player = fn_1_4ED10(lbl_1_bss_12C5C, self->player);
    if (!player || !(player->flags & 4)) {
        return 0;
    }
    if (!self->target || !targetListed(self)) {
        return 0;
    }
    return fn_1_1F9E4(self, player, self->target, 0);
}
