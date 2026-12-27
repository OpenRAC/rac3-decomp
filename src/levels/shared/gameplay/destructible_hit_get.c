#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L41_0041C1E8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *moby;
    /* 0x1C */ u8 p1c[4];
    /* 0x20 */ vu0_q point;
} LineTestHit;
extern LineTestHit D_L41_0025BAC0_0041C1E8;
extern struct DestructibleHitRecord *damage_queue_get(void *, s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);

/*
 * Returns the hit a destructible has queued (damage_queue_get, any mask) when its damage is at
 * least 3 and the attacker is a class 0x108F projectile that passes a line test 0.25 above and
 * below it, replacing the hit position by the contact point; hits of less than 3 damage are
 * dropped.
 * @return the hit block, or 0.
 */
struct DestructibleHitRecord *destructible_hit_get(struct Moby *moby) {
    struct DestructibleHitRecord *hit = damage_queue_get(moby, -1, 0);
    if (hit != 0) {
        if (hit->unk_29 >= 3) {
            if (((struct DestructibleHitGetRecord *)hit->unk_20)->unk_AA == 0x108F) {
                vu0_v4 line_start;
                vu0_v4 line_end;
                vu0_q attacker_pos, up_offset, line_start_q;
                qzero(&line_start);
                line_start.z = 0.25f;
                qzero(&line_end);
                line_end.z = -0.25f;
                __asm__("lqc2 %0, %1" : "=j"(up_offset) : "m"(line_start));
                __asm__("lqc2 %0, %1" : "=j"(attacker_pos) : "m"(((struct DestructibleHitGetRecord *)hit->unk_20)->unk_10));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(line_start_q) : "j"(up_offset), "j"(attacker_pos));
                __asm__("sqc2 %1, %0" : "=m"(line_start) : "j"(line_start_q));
                vec_add_ab(&line_end, &line_end, (u8 *)hit->unk_20 + 0x10);
                if (coll_line(&line_start, &line_end, 1, hit->unk_20, 0) != 0 && D_L41_0025BAC0_0041C1E8.moby == moby) {
                    *(vu0_q *)&hit->unk_00 = D_L41_0025BAC0_0041C1E8.point;
                } else {
                    qzero(hit);
                }
            }
        } else {
            moby->hit = 0xFF;
            hit = 0;
        }
    }
    return hit;
}
/* localdecomp:end func_L41_0041C1E8 */
