#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L02_00350478 */
typedef int s128_350478 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_350478;
typedef struct {
    u8 p00[0x10];
    f32 x;
    f32 y;
    u8 p18[8];
    u8 b20;
    u8 p21[3];
    u8 *p24;
    u8 p28[0xC];
    u16 h34;
    u8 p36[0xC];
    u8 b42;
    u8 b43;
    u8 p44[4];
    f32 f48;
    u8 p4C[0x14];
    u8 b60;
    u8 p61[7];
    u8 *p68;
    u8 p6C[0x29];
    u8 b95;
    u8 p96[2];
    s32 w98;
} SwampMonsterMoby;
typedef struct {
    u8 p00[0x30];
    f32 f30;
    u8 p34[0x10];
    u8 b44;
    u8 b45;
    u8 p46[0x11A];
    u8 a160[0xC0];
    f32 f220;
    f32 f224;
    u8 p228[0xC];
    s16 h234;
    u8 p236[0x9A];
    s32 w2D0;
    u8 p2D4[2];
    s16 h2D6;
    s32 w2D8;
    s32 w2DC;
} SwampMonsterVars;

extern s32 swamp_monster_upkeep(u8 *);
extern void moby_remove(void *);
extern s32 moby_substate_entered(void *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 rand_below(s32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_play_sound(s32, s32, void *);
extern s32 anim_frame_reached(void *, f32);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void fx_ring_spawn_level(void *, f32, f32, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void particle_spawn_falling(void *, void *, s32, s32);
extern void moby_killed_default(s32);
extern void death_list_add(void *, s32, s32);
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void walker_step_facing_point(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern s32 ball_damage_pushed_at_joint(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void swamp_monster_spit(void *, void *, void *, f32, s32);
extern s32 moby_state_entered(void *);
extern void swamp_monster_post_update(u8 *);

/* Update of the Swamp Monster: waits hidden in the swamp until woken, surfaces with rings and
   splashes, walks toward its target, attacks with a melee swing or spit, and dies when hit hard
   enough. */
void swamp_monster_update(SwampMonsterMoby *self) {
    SwampMonsterVars *pvars = (SwampMonsterVars *)self->p68;
    s32 hit_flags;
    s32 i;
    s32 j;
    s32 blend;
    s32 r2;
    s32 killed;
    f32 ground_z;
    f32 rf;
    f32 a1;
    V4_350478 points[3];

    if (swamp_monster_upkeep((u8 *)self)) {
        moby_remove(self);
        return;
    }
    switch (self->b95) {
    case 0:
        if (moby_substate_entered(self)) {
            if (pvars->h2D6 == 0) {
                pvars->h2D6 = (rand_int(0, 0x28) * 5 + 2) / 6;
            }
        }
        if (pvars->h234 == 1) {
            if (timer_tick_short(&pvars->h2D6)) {
                self->h34 &= 0xFFBE;
                self->h34 |= *(u16 *)(self->p24 + 0x44) & 0x1000;
                self->w98 = *(s32 *)(self->p24 + 0x10);
                moby_set_state(self, 3, 2);
                if (self->b43 != 0xB) {
                    moby_anim_blend(self, 0xB, 0, (rand_int(6, 0xE) * 5 + 2) / 6);
                }
                if (rand_below(2)) {
                    if (pvars->w2DC == 0) {
                        if (self->b43 != 0xC) {
                            moby_anim_blend(self, 0xC, 0, (rand_int(6, 0xE) * 5 + 2) / 6);
                        }
                    }
                }
                break;
            }
        }
        if (pvars->w2D8 != 0) {
            if (timer_tick_short(&pvars->h2D6)) {
                moby_set_state(self, 2, 1);
                pvars->w2D8 = 0;
                if (pvars->w2D0 < 0xFA) {
                    pvars->w2D0 = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 1:
        if (pvars->h234 == 1) {
            if (self->b43 != 7) {
                moby_anim_blend(self, 7, 0, 0x11);
            }
            moby_set_state(self, 8, 2);
        } else if (pvars->w2D0 == 0) {
            moby_set_state(self, 1, 0);
        }
        break;
    case 2:
        if (pvars->h234 != 1) {
            if (self->b20 != 3 && self->b20 != 8 && self->b20 != 9) {
                if (self->b43 != 0xF) {
                    moby_anim_blend(self, 0xF, 0, 0x15);
                }
                moby_set_state(self, 2, 1);
                pvars->w2D0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        hit_flags = enemy_knockback_update(self, pvars->a160);
        if (moby_substate_entered(self)) {
            if (self->b43 == 0x10) {
                moby_play_sound(4, 0, self);
            }
        }
        if (self->b42 == 2 || self->b42 == 0x10) {
            if (anim_frame_reached(self, 25.0f)) {
                ground_z = raycast_down_height_front(&self->x, 0, self, 2.0f) + 0.2f;
                *(s128_350478 *)&points[0] = *(s128_350478 *)&self->x;
                points[0].z = ground_z - 0.2f;
                fx_ring_spawn_level(points, 9.0f, 1.025f, 3);
                fx_ring_spawn_level(points, 9.0f, 1.025f, 3);
                for (i = 0x13; i >= 0; i--) {
                    f32 ang = rand_angle();
                    f32 mag = rand_range(0.0f, 0.060000002f);
                    points[1].x = fast_cos(ang) * mag;
                    points[1].y = fast_sin(ang) * mag;
                    points[1].z = rand_range(0.060000002f, 0.16000001f);
                    points[2].x = points[0].x + points[1].x * 8.0f;
                    points[2].y = points[0].y + points[1].x * 8.0f;
                    points[2].z = ground_z - rand_range(0.0f, 0.2f);
                    blend = rand_below(2);
                    particle_spawn_falling(points, &points[1], blend, rand_int(0x5A, 0x78));
                }
            }
        }
        killed = hit_flags & 1;
        if (((u8)killed && self->b42 != 0x10) ||
            (self->b42 == 0x10 && anim_frame_reached(self, 38.0f))) {
            moby_killed_default((s32)self);
            death_list_add(self, 0, 0);
            return;
        }
        if (hit_flags & 2) {
            if (0.0f < pvars->f30) {
                if (self->b43 != 4) {
                    moby_anim_blend(self, 4, 0, 8);
                }
                if (pvars->h234 == 1) {
                    moby_set_state(self, 4, 2);
                } else {
                    moby_set_state(self, 2, 1);
                    pvars->w2D0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    }
    switch (self->b20) {
    case 1:
        break;
    case 2:
        if (self->b42 == 0xF) {
            if (self->b60 & 2) {
                if (self->b43 != 1) {
                    moby_anim_blend(self, 1, 0, 0x15);
                }
            }
        } else if (self->b42 == 1) {
            if (self->b60 & 2) {
                if (self->b43 != 0xF) {
                    moby_anim_blend(self, 0xF, 0, 0x15);
                }
            }
        }
        break;
    case 3:
        if (self->b42 == 0xB) {
            if (anim_frame_reached(self, 2.0f)) {
                ground_z = raycast_down_height_front(&self->x, 0, self, 2.0f) + 0.2f;
                *(s128_350478 *)&points[0] = *(s128_350478 *)&self->x;
                points[0].z = ground_z - 0.2f;
                fx_ring_spawn_level(points, 9.0f, 1.025f, 3);
                fx_ring_spawn_level(points, 9.0f, 1.025f, 3);
                for (j = 0x13; j >= 0; j--) {
                    f32 ang = rand_angle();
                    f32 mag = rand_range(0.0f, 0.060000002f);
                    points[1].x = fast_cos(ang) * mag;
                    points[1].y = fast_sin(ang) * mag;
                    points[1].z = rand_range(0.060000002f, 0.16000001f);
                    points[2].x = points[0].x + points[1].x * 8.0f;
                    points[2].y = points[0].y + points[1].x * 8.0f;
                    points[2].z = ground_z - rand_range(0.0f, 0.2f);
                    blend = rand_below(2);
                    particle_spawn_falling(points, &points[1], blend, rand_int(0x5A, 0x78));
                }
            }
        }
        walker_turn_towards(self, fast_atan2(pvars->f220 - self->x, pvars->f224 - self->y));
        if (self->b60 & 2) {
            if (vec_distance_xy(&self->x, &pvars->f220) < 9.0f) {
                if (self->b43 != 6) {
                    moby_anim_blend(self, 6, 0, 8);
                }
                moby_set_state(self, 6, -1);
            } else {
                if (self->b43 != 7) {
                    moby_anim_blend(self, 7, 0, (rand_int(0xA, 0xF) * 5 + 2) / 6);
                }
                moby_set_state(self, 8, -1);
            }
        }
        break;
    case 4:
        walker_turn_towards(self, fast_atan2(pvars->f220 - self->x, pvars->f224 - self->y));
        if (vec_distance_xy(&self->x, &pvars->f220) < 9.0f) {
            if (self->b43 != 6) {
                moby_anim_blend(self, 6, 0, 8);
            }
            moby_set_state(self, 6, -1);
        } else {
            if (self->b43 != 7) {
                moby_anim_blend(self, 7, 0, (rand_int(8, 0x14) * 5 + 2) / 6);
            }
            moby_set_state(self, 8, -1);
        }
        break;
    case 5:
        walker_step_facing_point(self, &pvars->f220);
        if (vec_distance_xy(&self->x, &pvars->f220) < 7.0f) {
            if (self->b43 != 6) {
                moby_anim_blend(self, 6, 0, 8);
            }
            moby_set_state(self, 6, -1);
        }
        break;
    case 6:
        walker_turn_towards(self, fast_atan2(pvars->f220 - self->x, pvars->f224 - self->y));
        if (self->b60 & 2) {
            moby_set_state(self, 7, -1);
            if (self->b43 != 9) {
                moby_anim_blend(self, 9, 0, 3);
            }
        }
        break;
    case 7:
        if (self->b60 & 2) {
            moby_set_state(self, 0xA, -1);
            if (self->b43 != 0xF) {
                moby_anim_blend(self, 0xF, 6, 0x19);
            }
        }
        if (moby_anim_frame_number(self) < 3.0f || 18.0f < moby_anim_frame_number(self)) {
            walker_turn_towards(self, fast_atan2(pvars->f220 - self->x, pvars->f224 - self->y));
        }
        if (moby_anim_frame_number(self) < 10.0f) {
            ball_damage_pushed_at_joint((u8 *)self, 1, 1.75f, 0x10008, (f32)pvars->b45, 2.5f, 0, 1, 0);
            ball_damage_pushed_at_joint((u8 *)self, 2, 1.5f, 0x10008, (f32)pvars->b45, 2.5f, 0, 1, 0);
        }
        break;
    case 8:
        walker_turn_towards(self, fast_atan2(pvars->f220 - self->x, pvars->f224 - self->y));
        if (self->b60 & 2) {
            moby_set_state(self, 9, -1);
            if (self->b43 != 0xA) {
                moby_anim_blend(self, 0xA, 0, 8);
            }
        }
        break;
    case 9:
        walker_turn_towards(self, fast_atan2(pvars->f220 - self->x, pvars->f224 - self->y));
        if (anim_frame_reached(self, 32.0f)) {
            if (self->b42 == 0xA) {
                moby_set_state(self, 0xA, -1);
                if (self->b43 != 0xF) {
                    moby_anim_blend(self, 0xF, 4, (rand_int(0x19, 0x1E) * 5 + 2) / 6);
                }
                if (rand_below(6) == 0) {
                    if (self->b43 != 0) {
                        moby_anim_blend(self, 0, 0xA, 0x19);
                    }
                }
            }
        }
        if (anim_frame_reached(self, 8.0f)) {
            moby_point_position(self, 0, points);
            vec_sub_ab(&points[1], &pvars->f220, points);
            vec_set_length(&points[1], &points[1], 0.6f);
            swamp_monster_spit(self, &points[1], points, (f32)pvars->b44, 0);
        }
        break;
    case 10:
        if (moby_state_entered(self)) {
            self->f48 = rand_range(0.85f, 1.15f);
        }
        walker_turn_towards(self, fast_atan2(pvars->f220 - self->x, pvars->f224 - self->y));
        if (self->b60 & 2) {
            moby_set_state(self, 4, -1);
            if (self->b43 != 0xD) {
                moby_anim_blend(self, 0xD, 0, 0x15);
            }
        }
        break;
    }
    swamp_monster_post_update((u8 *)self);
}
/* localdecomp:end func_L02_00350478 */
