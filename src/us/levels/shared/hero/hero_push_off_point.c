#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"
#include "structs/hero.h"


extern struct Hero D_1A4BE0;
/* localdecomp:start func_L01_004FB518 */
extern f32 vec_length_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x20A];
    /* 0x20A */ short unk_20A;
} HeroPushOffPointData;


/* Pushes the hero toward a target around a point: when slow and in one of a few states it arms a
 * counter, and while armed it eases a speed toward the target direction and writes it to the hero's
 * velocity. */
void hero_push_off_point_us(void)
{
    struct Hero *p = (struct Hero *)&D_1A4BE0;
    f32 v;
    f32 dist, range, ang;

    if (p->wall_hit != 0) {
        if (0.0f < p->ground_clearance) {
            if (p->speed_own_a < 0.0500000045f) {
                dist = vec_length_us(&p->intended_vel);
                if (dist < 0.0500000045f) {
                    if (p->stick_mag < 0.2f) {
                        int state = p->state_type;

                        if (state == 0 || state == 2 || state == 4 || state == 10
                            || state == 1) {
                            HeroPushOffPointData *q = (u8 *)&D_1A4BE0;

                            q->unk_20A = 5;
                        }
                    }
                }
            }
        }
    }
    p = (struct Hero *)&D_1A4BE0;
    if (p->unk_20A != 0) {
        dist = vec_distance_xy_us(&p->pos, &p->wall_contact_point);
        range = p->radius * 0.9f;
        if (dist < range) {
            f32 dx = p->pos.x - p->wall_contact_point.x;
            f32 dy = p->pos.y - p->wall_contact_point.y;

            ang = fast_atan2_us(dx, dy);
            if (dist < p->radius * 0.05f)
                ang = p->rot.z;
            v = dist - range;
            game_spring(&v, &p->push_distance, 0.0f, 0.0299999993f, 0.300000012f, 0.0466666669f);
            p->carry_accum.x = fast_cos_us(ang) * p->push_distance;
            p->carry_accum.y = fast_sin_us(ang) * p->push_distance;
            p->carry_accum.z = 0.0f;
        }
    } else {
        *(int *)&p->push_distance = 0;
    }
}
/* localdecomp:end func_L01_004FB518 */
