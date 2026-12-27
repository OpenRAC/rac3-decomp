#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L28_00333448 */
#include "vu0.h"


typedef struct {
    vu0_v4 vel;
    u8 pad10[0x20 - 0x10];
    s32 path;
    f32 max_speed;
    f32 range;
    s16 pull_to_path;
    s16 lengths_ready;
} WaterCurrentVars;

extern struct Hero hero;
extern struct MapPathTable *map_path_table[];
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 spline_nearest(void *, void *, void *, void *, void *, s32, f32, f32, f32);
extern s32 spline_advance(void *, void *, void *, void *, s32, f32);

/* Water current along a spline: while the hero is within range and swimming, adds velocity
   towards a point 2 units further along the path and carries him with it, optionally pulling him
   towards the path. Of several currents only the nearest acts. */
void water_current_update(struct Moby *moby) {
    vu0_v4 nearest;
    vu0_v4 ahead;
    vu0_v4 push;
    vu0_v4 to_path;
    f32 path_param;
    s32 segment;
    struct WaterCurrentVars *pvars;
    struct MapPathTable *path;
    s32 i;
    s32 at_end;
    f32 distance;
    f32 max_pull;
    struct Hero *ratchet;
    struct Hero *hero_push;
    struct Hero *hero_after;

    pvars = moby->pvar;
    if (pvars == 0 || pvars->path == -1) {
        return;
    }
    path = map_path_table[pvars->path];
    /* First frame: store each segment's length in the w of its start point. */
    if (pvars->lengths_ready == 0) {
        pvars->lengths_ready = 1;
        for (i = 0; i < path->count - 1; i++) {
            path->pts[i].w = vec_distance(&path->pts[i], &path->pts[i + 1]);
        }
        path->pts[i].w = vec_distance(&path->pts[i], &path->pts[0]);
        moby->update_dist = 0xFF;
    }
    ratchet = (&hero);
    if (ratchet->state_type == 0x11 || ratchet->state_type == 0x12 ||
        ratchet->prev_state_type == 0x11 || ratchet->prev_state_type == 0x12 ||
        ratchet->state == 0x12 || ratchet->prev_state == 0x12) {
        spline_nearest(path, &hero.pos, &nearest, &path_param, &segment, 0, 999.0f, 5.0f, 0.0f);
        at_end = spline_advance(path, &ahead, &path_param, &segment, 0, 2.0f);
        distance = vec_distance_xy(&hero.pos, &nearest);
        if (pvars->range < distance) {
            return;
        }
        hero_push = (&hero);
        if (hero_push->state_type == 0x11 || hero_push->state_type == 0x12) {
            if (hero_push->unk_2864 < distance) {
                return;
            }
            hero_push->unk_2864 = distance;
            if (at_end == 0) {
                {
                    vu0_q qa, qb, qr;
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(nearest));
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(ahead));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                    __asm__("sqc2 %1, %0" : "=m"(push) : "j"(qr));
                }
                vec_set_length(&push, &push, 0.0028000001f);
                {
                    vu0_q qa, qb, qr;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->vel));
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(push));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                    __asm__("sqc2 %1, %0" : "=m"(pvars->vel) : "j"(qr));
                }
                pvars->vel.z = 0.0f;
                if (pvars->max_speed < vec_length(pvars)) {
                    vec_set_length(pvars, pvars, pvars->max_speed);
                }
                hero_push->carry_accum = pvars->vel;
                if (pvars->pull_to_path != 0) {
                    {
                        vu0_q qa, qb, qr;
                        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(nearest));
                        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&hero.pos));
                        __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                        __asm__("sqc2 %1, %0" : "=m"(to_path) : "j"(qr));
                    }
                    to_path.z = 0.0f;
                    max_pull = pvars->max_speed * 0.4f;
                    if (max_pull < vec_length(&to_path)) {
                        vec_set_length(&to_path, &to_path, max_pull);
                    }
                    {
                        vu0_q qa, qb, qr;
                        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(hero_push->carry_accum));
                        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(to_path));
                        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                        __asm__("sqc2 %1, %0" : "=m"(hero_push->carry_accum) : "j"(qr));
                    }
                }
            } else {
                vec_set_length(pvars, pvars, vec_length(pvars) * 0.982f);
                hero_push->carry_accum = pvars->vel;
            }
            hero_after = (&hero);
            if (hero_after->state_type == 0x12 && hero_after->prev_state == 0x12 &&
                hero_after->state_timer < 2) {
                if (0.030000001f < hero_after->speed) {
                    hero_after->speed = 0.030000001f;
                }
                qzero(&hero_after->momentum);
            }
        } else if ((hero_push->prev_state_type == 0x12 || hero_push->prev_state_type2 == 0x12) &&
                   (hero_push->state_type == 4 || hero_push->state_type == 5)) {
            vec_set_length(pvars, pvars, vec_length(pvars) * 0.982f);
            hero_push->carry_accum = pvars->vel;
            if (hero_push->jump_lockout_timer < 0x1D) {
                hero_push->jump_lockout_timer = 0x1D;
            }
        }
    }
}
/* localdecomp:end func_L28_00333448 */
