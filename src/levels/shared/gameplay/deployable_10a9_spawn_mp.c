#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/deployable_10a9_spawn_mp.h"
#include "pvars/shared_effects.h"
#include "pvars/shared_gameplay.h"
#include "structs/levels_records.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00552750 */
extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_angle_mp(void);
extern void vec_set_length(void *, void *, f32);
extern void gravity_up_mp(struct MpHero *, u8 *, u8 *);

/* Spawns a deployable (class 0x10A9) for a hero at a position with a velocity, oriented like the
   hero's body and starting almost flat; a nonzero flag starts it already landed (state 1).
   Records the local up direction used as gravity. Returns the moby or 0. */
struct Moby *deployable_10a9_spawn_mp(s32 source_moby, struct MpHero *ratchet, u8 *start, u8 *velocity, s32 landed, f32 a5) {
    struct Moby *moby = moby_spawn(0x10A9, 0x80);
    struct Deployable10a93Vars *pvars;
    u8 stamp;
    u8 *pos;
    u8 *up_row;
    if (moby != 0) {
        pvars = moby->pvar;
        stamp = 0xFF;
        moby->draw_dist = stamp;
        moby->update_dist = stamp;
        if (landed != 0) {
            moby->state = 1;
        } else {
            moby->state = 0;
        }
        up_row = &moby->matrix[2];
        pos = &moby->position;
        *(vu0_q *)pos = *(vu0_q *)start;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)velocity;
        pvars->angle = rand_angle_mp();
        pvars->unk_18 = 0.005f;
        pvars->unk_1C = 0.01f;
        pvars->unk_24 = -1;
        pvars->unk_28 = a5;
        pvars->unk_30 = 0x19;
        pvars->unk_14 = 0;
        pvars->ratchet = ratchet;
        moby->scale = moby->pclass->scale * 3.25f;
        moby->opacity = 0x14;
        moby->mode_flags |= 0x100;
        *(s32 *)&moby->parent = source_moby;
        moby->matrix[0] = ratchet->body_moby->matrix[0];
        moby->matrix[1] = ratchet->body_moby->matrix[1];
        moby->matrix[2] = ratchet->body_moby->matrix[2];
        vec_set_length(&moby->matrix[1], &moby->matrix[1], pvars->unk_18);
        vec_set_length(up_row, up_row, pvars->unk_1C);
        moby->mode_flags |= 4;
        moby->collision = 0;
        pvars->unk_70 = ratchet != 0 && ratchet->magnet_mode != 0;
        gravity_up_mp(ratchet, pos, &pvars->unk_60);
        vec_set_length(&pvars->unk_60, &pvars->unk_60, 0.0048f);
    }
    return moby;
}
/* localdecomp:end func_L39_00552750 */

/* localdecomp:start func_L39_00552920 */

extern u8 mp_sound_state[];
extern u8 coll_hit_point_mp[];
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern s32 timer_tick(void *);
extern u8 gravity_step_magnetic(void *, void *, void *, s32, f32);
extern f32 hero_up_component_mp(void *, void *);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void draw_callback_add(void *, void *);
extern void deployable_10a9_draw_flying_mp(u8 *);
extern void deployable_10a9_draw_mp(struct Moby *);
extern void deployable_10a9_draw_state4_mp(struct Moby *);
extern void deployable_10a9_draw_dying_mp(struct Moby *);
extern void deployable_10a9_trail_mp(void *, void *, void *);
extern s32 player_moby_list_full(s32);
extern void player_moby_list_add(void *, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 sound_slot_is_playing_mp(void *, s32);
extern void light_remove(s32);
extern void sound_stop_mp(s32);
extern void player_moby_list_remove(void *, s32);
extern void moby_update_bounds(void *);
extern void moby_remove(void *);


typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} Deployable10a9SpawnMpUnk20;


/* Update of the class 0x10A9 deployable. It flies under gravity until it hits something (state
   0), joins its owner's list (1), grows to full size (2), then stays for a limited time (3 and
   4) before fading out and being removed (5); leaving the world removes it at once. Finally
   updates the moby's bounds at its current size. */
void deployable_10a9_update_mp(struct Moby *moby) {
    struct Deployable10a9Vars *pvars = moby->pvar;
    struct MpHero *ratchet = pvars->ratchet;
    vu0_v4 prev;
    vu0_v4 step;
    vu0_v4 point;
    vu0_v4 other;
    Deployable10a9UpdateView damage;
    f32 base_scale;
    s32 landed_on;
    s32 cnt;
    s32 sound_slot;
    struct SoundSlot *sound;
    struct CameraVehicleRecord *o2;

    switch (moby->state) {
    case 0:
        prev = moby->position;
        vec_set_length(&step, &pvars->strength, 0.2f);
        vec_add_ab(&step, &step, &moby->position);
        pvars->velocity = gravity_step_magnetic(&pvars->strength, &step, pvars, pvars->velocity, 0.0048f);
        vec_add_ab(&moby->position, pvars, &moby->position);
        if (moby->position.x < 2.0f || moby->position.x > 1021.0f ||
            moby->position.y < 2.0f || moby->position.y > 1021.0f ||
            moby->position.z < 2.0f || moby->position.z > 1021.0f) {
            goto cleanup;
        }
        landed_on = 0;
        if (++pvars->counter >= 0x1A) {
            vec_sub_ab(&point, &moby->position, &ratchet->position);
            if (hero_up_component_mp(ratchet, &point) < 0.5f) {
                vec_set_length(&point, &ratchet->matrix_z, -3.0f);
                vec_add_ab(&point, &point, &prev);
                if (coll_line(&prev, &point, 2, 0, 0) == 0) {
                    landed_on = -1;
                }
            }
        }
        if (landed_on == 0) {
            ratchet->body_moby->collision = 0;
            landed_on = coll_line(&prev, &moby->position, 0x10, moby->parent, 0);
            o2 = (struct CameraVehicleRecord *)ratchet->body_moby;
            o2->collision = ((Deployable10a9SpawnMpUnk20 *)(*(u8 **)&o2->unk_20[4]))->unk_10;
            if (landed_on == 0) {
                goto state0_check;
            }
        }
        if (landed_on != -1) {
            moby->position = *(vu0_v4 *)coll_hit_point_mp;
            pvars->unk_50 = *(vu0_v4 *)coll_hit_point_mp;
        } else {
            moby->position = prev;
            *(vu0_v4 *)&pvars->unk_50 = prev;
        }
        vec_set_length(&point, &pvars->strength, 0.1f);
        vec_add_ab(&moby->position, &moby->position, &point);
        pvars->counter = 0;
        moby_set_state(moby, 1, -1);
        vec_set_length(&moby->matrix[2], &pvars->strength, 1.0f);
        moby->matrix[0] = *(vu0_v4 *)&ratchet->body_moby->matrix[0];
        vec3_cross(&moby->matrix[1], &moby->matrix[0], &moby->matrix[2]);
        vec3_cross(&moby->matrix[0], &moby->matrix[2], &moby->matrix[1]);
        vec_set_length(&moby->matrix[1], &moby->matrix[1], pvars->unk_18);
        vec_set_length(&moby->matrix[2], &moby->matrix[2], pvars->unk_1C);
        other = *(vu0_v4 *)&pvars->unk_00;
        vec_scale(&other, &other, 3.0f);
        other.w = 5627.925f;
        damage_info_fill(&damage, moby, 0x10000, 5.0f, &other);
        damage.b[0x19] = 1;
        ((Deployable10a9SpawnView *)damage.b)->oclass = moby->oclass;
        damage.b[0x18] = 0;
        ball_damage(&moby->position, 0, 1.0f, moby, &damage);
    state0_check:
        point = moby->position;
        point.w = 2.0f;
        if (sphere_in_view_mp(&point, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_flying_mp, moby);
        other = moby->position;
        deployable_10a9_trail_mp(moby, &other, &prev);
        goto draw;
    case 1:
        if (player_moby_list_full(ratchet->player_index) == 0) {
            player_moby_list_add(moby, ratchet->player_index);
        }
        pvars->unk_44 = 0;
        pvars->unk_48 = 0;
        pvars->unk_4C = 0;
        pvars->unk_34 = 0;
        pvars->unk_38 = 0;
        pvars->unk_3C = 0;
        pvars->unk_40 = 0;
        moby_play_sound_mp(1, 0, moby);
        moby_set_state(moby, 2, -1);
        goto draw;
    case 2:
        if (moby->position.x < 2.0f || moby->position.x > 1021.0f ||
            moby->position.y < 2.0f || moby->position.y > 1021.0f ||
            moby->position.z < 2.0f || moby->position.z > 1021.0f) {
            goto cleanup;
        }
        if (pvars->unk_18 < 2.2f) {
            pvars->unk_18 = pvars->unk_18 + 0.02f;
        }
        if (pvars->unk_1C < 1.2f) {
            pvars->unk_1C = pvars->unk_1C + 0.02f;
        }
        if (2.2f <= pvars->unk_18) {
            if (1.2f <= pvars->unk_1C) {
                moby_set_state(moby, 3, -1);
            }
        }
        vec_set_length(&moby->matrix[1], &moby->matrix[1], pvars->unk_18);
        vec_set_length(&moby->matrix[2], &moby->matrix[2], pvars->unk_1C);
        vec_set_length(&step, &pvars->strength, 0.01f);
        vec_add_ab(&moby->position, &moby->position, &step);
        point = moby->position;
        point.w = 2.0f;
        if (sphere_in_view_mp(&point, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_mp, moby);
        other = moby->position;
        deployable_10a9_trail_mp(moby, &other, &prev);
        goto draw;
    case 3:
        if (++pvars->counter >= 0x5DD) {
            pvars->counter = 0;
            moby_set_state(moby, 5, -1);
        }
        if (sound_slot_is_playing_mp(moby, pvars->sound_slot) == 0) {
            pvars->sound_slot = moby_play_sound_mp(0, 4, moby);
        }
        step = moby->position;
        step.w = 2.0f;
        if (sphere_in_view_mp(&step, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_mp, moby);
        goto draw;
    case 4:
        if (++pvars->counter >= 0x342) {
            pvars->counter = 0;
            moby_set_state(moby, 5, -1);
        }
        if (timer_tick(&pvars->timer) != 0) {
            moby_set_state(moby, 2, -1);
            pvars->unk_40 = 0;
            pvars->timer = 0x19;
        }
        step = moby->position;
        step.w = 2.0f;
        if (sphere_in_view_mp(&step, 0, 96.0f) < 0) {
            goto draw;
        }
        draw_callback_add(deployable_10a9_draw_state4_mp, moby);
        goto draw;
    case 5:
        if (++pvars->counter >= 0x12) {
        cleanup:
            if (pvars->slot != -1) {
                light_remove(pvars->slot);
            }
            pvars->slot = -1;
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = mp_sound_state + (sound_slot << 7);
                if (sound->owner == moby && sound->state != 0) {
                    sound_stop_mp(sound_slot);
                }
            }
            pvars->sound_slot = -1;
            player_moby_list_remove(moby, ratchet->player_index);
            moby_remove(moby);
            return;
        }
        draw_callback_add(deployable_10a9_draw_dying_mp, moby);
        goto draw;
    default:
        goto draw;
    }
draw:
    base_scale = moby->scale;
    moby->scale = pvars->unk_18 * base_scale;
    moby->hit = 0xFF;
    moby->collision = moby->pclass->collision;
    moby_update_bounds(moby);
    moby->scale = base_scale;
    moby->collision = 0;
}
/* localdecomp:end func_L39_00552920 */

/* localdecomp:start func_L39_00553148 */
extern f32 rand_range_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 dist2_xy(void *, void *);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern void holo_quad(void *, void *, s32, u32, f32, f32, f32, s32);
extern void holo_masked_strip(void *, void *, s32, s32, u32, f32, f32, f32, f32, f32, f32, s32);
extern u8 view_camera_mp[];
extern u32 deployable_10a9_billboard_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_core_quad_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_outer_quad_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_ring_quad_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_flat_strip_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_slow_strip_colors[] __attribute__((section(".sdata")));
extern u32 deployable_10a9_fast_strip_colors[] __attribute__((section(".sdata")));
extern s32 deployable_10a9_billboard_on;
__asm__(".extern D_L39_0024B158, 4");
extern s32 deployable_10a9_core_quad_on;
__asm__(".extern D_L39_0024B15C, 4");
extern s32 deployable_10a9_outer_quad_on;
__asm__(".extern D_L39_0024B160, 4");
extern s32 deployable_10a9_ring_quad_on;
__asm__(".extern D_L39_0024B164, 4");
extern s32 deployable_10a9_flat_strip_on;
__asm__(".extern D_L39_0024B168, 4");
extern s32 deployable_10a9_slow_strips_on;
__asm__(".extern D_L39_0024B16C, 4");
extern s32 deployable_10a9_fast_strips_on;
__asm__(".extern D_L39_0024B170, 4");
extern f32 deployable_10a9_near_fade_start;
__asm__(".extern D_L39_0024B174, 4");
extern f32 deployable_10a9_near_fade_end;
__asm__(".extern D_L39_0024B178, 4");
extern f32 deployable_10a9_far_fade_start;
__asm__(".extern D_L39_0024B17C, 4");
extern f32 deployable_10a9_far_fade_end;

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2548];
    /* 0x2548 */ s32 unk_2548;
} Deployable10a9SpawnMpUnk18;

__asm__(".extern D_L39_0024B180, 4");

/* Draw callback of the grown deployable: spins its layers at random rates and draws them in the
   owner team's colors, fading some in or out with the flat distance to the point at
   `view_camera_mp`. Each layer has its own on/off switch. */
void deployable_10a9_draw_mp(struct Moby *moby) {
    u8 state;
    struct Deployable10a92Vars *pvars;
    f32 *q;
    f32 *p;
    s32 team;
    f32 distance;
    f32 r;
    f32 near_fade;
    f32 far_fade;

    if (moby != 0) {
        state = moby->state;
        if (state != 0xFE) {
            if (state == 0xFD) {
                return;
            }
            pvars = moby->pvar;
            if (pvars != 0) {
                
                team = ((Deployable10a9SpawnMpUnk18 *)(*(u8 **)&pvars->unk_18[20]))->unk_2548;
                pvars->roll_44 = angle_add(pvars->roll_44, rand_range_mp(-0.5f, -1.0f) * DEG_TO_RAD(1.0f));
                pvars->texture_turn_34 = angle_add(pvars->texture_turn_34, rand_range_mp(-1.0f, -2.0f) * DEG_TO_RAD(1.0f));
                pvars->roll_48 = angle_add(pvars->roll_48, rand_range_mp(-1.0f, -1.5f) * DEG_TO_RAD(1.0f));
                pvars->push = angle_add(pvars->push, rand_range_mp(-1.5f, -2.5f) * DEG_TO_RAD(1.0f));
                pvars->roll_4C = angle_add(pvars->roll_4C, rand_range_mp(-0.5f, -1.5f) * DEG_TO_RAD(1.0f));
                pvars->texture_turn_3C = angle_add(pvars->texture_turn_3C, rand_range_mp(-0.5f, -1.5f) * DEG_TO_RAD(1.0f));
                distance = dist2_xy(&moby->position, view_camera_mp);
#ifdef VERSION_KR
                near_fade = distance < deployable_10a9_near_fade_end ? (distance - deployable_10a9_near_fade_start) / (deployable_10a9_near_fade_end - deployable_10a9_near_fade_start) : 1.0f;
                near_fade = near_fade > 0.0f ? near_fade : 0.0f;
#else
                r = distance < deployable_10a9_near_fade_end ? (distance - deployable_10a9_near_fade_start) / (deployable_10a9_near_fade_end - deployable_10a9_near_fade_start) : 1.0f;
                near_fade = r < 0.0f ? 0.0f : r;
#endif
#ifdef VERSION_KR
                far_fade = distance < deployable_10a9_far_fade_end ? (distance - deployable_10a9_far_fade_start) / (deployable_10a9_far_fade_end - deployable_10a9_far_fade_start) : 1.0f;
                far_fade = far_fade > 0.0f ? far_fade : 0.0f;
#else
                r = distance < deployable_10a9_far_fade_end ? (distance - deployable_10a9_far_fade_start) / (deployable_10a9_far_fade_end - deployable_10a9_far_fade_start) : 1.0f;
                if (r < 0.0f) {
                    far_fade = 0.0f;
                } else {
                    far_fade = r;
                }
#endif
                if (deployable_10a9_billboard_on) {
                    fx_billboard(&moby->position, 0x39, deployable_10a9_billboard_colors[team], 1, 0.1875f, 0.0f, pvars->texture_turn_34);
                    fx_billboard(&moby->position, 0x39, deployable_10a9_billboard_colors[team], 1, 0.1875f, 0.0f, -pvars->texture_turn_3C);
                }
                if (deployable_10a9_core_quad_on) {
                    holo_quad(moby, &moby->position, 0xB, deployable_10a9_core_quad_colors[team], 0.22500001f, 0.01f, pvars->push, 1);
                }
                if (far_fade > 0.25f && deployable_10a9_outer_quad_on) {
                    u32 color = deployable_10a9_outer_quad_colors[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_quad(moby, &moby->position, 0xB, color, 1.0f, 0.01f, pvars->push, 1);
                }
                if (far_fade > 0.0f && deployable_10a9_ring_quad_on) {
                    u32 color = deployable_10a9_ring_quad_colors[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_quad(moby, &moby->position, 8, color, 1.1f, 0.01f, pvars->push, 1);
                }
                if (deployable_10a9_flat_strip_on) {
                    f32 s = 1.0f - near_fade;
                    u32 color = deployable_10a9_flat_strip_colors[team];
                    if (s * 3.0f + 1.0f != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * s * 3.0f + 1.0f);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, color, 1.0f, 1.0f, 1.0f, pvars->roll_44, pvars->texture_turn_34, 0.0f, 0);
                }
                if (near_fade > 0.2f && deployable_10a9_slow_strips_on) {
                    u32 color = deployable_10a9_slow_strip_colors[team];
                    if (near_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * near_fade);
                        alpha = alpha > 0x7F ? 0x7F : alpha;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, color, 1.0f, 1.0f, 1.0f, pvars->roll_48, pvars->push, 0.02f, 0);
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, color, 1.0f, 1.0f, 1.0f, pvars->roll_48, pvars->push, -0.02f, 0);
                }
                if (deployable_10a9_fast_strips_on) {
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, deployable_10a9_fast_strip_colors[team], 1.0f, 1.0f, 1.0f, pvars->roll_4C, pvars->texture_turn_3C, 0.04f, 0);
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, deployable_10a9_fast_strip_colors[team], 1.0f, 1.0f, 1.0f, pvars->roll_4C, pvars->texture_turn_3C, -0.04f, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00553148 */

/* localdecomp:start func_L39_005537B8 */
extern u32 deployable_10a9_core_quad_colors_005537B8[] __attribute__((section(".sdata")));
typedef struct Deployable10A9Pvars {
    u8 pad00[0x2C];
    u8 *unk_2C;
    u8 pad30[4];
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    f32 ring_size;
    f32 angle;
    f32 unk_48;
    f32 unk_4C;
} Deployable10A9Pvars;

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2548];
    /* 0x2548 */ s32 unk_2548;
} Deployable10A9PvarsUnk2C;


__asm__(".extern D_L39_0024B158, 4");
__asm__(".extern D_L39_0024B15C, 4");
__asm__(".extern D_L39_0024B160, 4");
__asm__(".extern D_L39_0024B164, 4");
__asm__(".extern D_L39_0024B168, 4");
__asm__(".extern D_L39_0024B16C, 4");
__asm__(".extern D_L39_0024B170, 4");
/* Draw callback of the deployable in state 4: the same spinning team-colored layers with fixed
   colors for some, plus a ring that keeps growing up to 1.1. */
void deployable_10a9_draw_state4_mp(struct Moby *moby) {
    u8 state;
    Deployable10A9Pvars *pvars;
    s32 team;
    f32 ring_size;
    if (moby != 0) {
        state = moby->state;
        if (state != 0xFE) {
            if (state == 0xFD) {
                return;
            }
            pvars = moby->pvar;
            if (pvars != 0) {
                team = ((Deployable10A9PvarsUnk2C *)pvars->unk_2C)->unk_2548;
                pvars->angle = angle_add(pvars->angle, rand_range_mp(-0.5f, -1.0f) * DEG_TO_RAD(1.0f));
                pvars->unk_34 = angle_add(pvars->unk_34, rand_range_mp(-1.0f, -2.0f) * DEG_TO_RAD(1.0f));
                pvars->unk_48 = angle_add(pvars->unk_48, rand_range_mp(-1.0f, -1.5f) * DEG_TO_RAD(1.0f));
                pvars->unk_38 = angle_add(pvars->unk_38, rand_range_mp(-1.5f, -2.5f) * DEG_TO_RAD(1.0f));
                pvars->unk_4C = angle_add(pvars->unk_4C, rand_range_mp(-0.5f, -1.5f) * DEG_TO_RAD(1.0f));
                pvars->unk_3C = angle_add(pvars->unk_3C, rand_range_mp(-0.5f, -1.5f) * DEG_TO_RAD(1.0f));
                if (deployable_10a9_billboard_on != 0) {
                    fx_billboard(&moby->position, 0x39, deployable_10a9_billboard_colors[team], 1, 0.2f, 0.0f, pvars->unk_34);
                    fx_billboard(&moby->position, 0x39, deployable_10a9_billboard_colors[team], 1, 0.2f, 0.0f, -pvars->unk_3C);
                }
                if (deployable_10a9_core_quad_on != 0) {
                    holo_quad(moby, &moby->position, 0xB, deployable_10a9_core_quad_colors_005537B8[team], 0.22500001f, 0.01f, pvars->unk_38, 1);
                }
                if (deployable_10a9_outer_quad_on != 0) {
                    holo_quad(moby, &moby->position, 0xB, 0x1510107F, 1.0f, 0.01f, pvars->unk_38, 1);
                }
                ring_size = pvars->ring_size;
                if (ring_size < 1.1f) {
                    u8 *p = &moby->position;
                    ring_size = ring_size + 0.05f;
                    pvars->ring_size = ring_size;
                    if (deployable_10a9_ring_quad_on != 0) {
                        holo_quad(moby, p, 8, 0x25204080, ring_size, 0.01f, pvars->unk_38, 1);
                    }
                    holo_quad(moby, p, 8, 0xF204080, 1.1f, 0.01f, pvars->unk_38, 1);
                }
                if (deployable_10a9_flat_strip_on != 0) {
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, deployable_10a9_flat_strip_colors[team], 1.0f, 1.0f, 1.0f, pvars->angle, pvars->unk_34, 0.0f, 0);
                }
                if (deployable_10a9_slow_strips_on != 0) {
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, 0x2F204080, 1.0f, 1.0f, 1.0f, pvars->unk_48, pvars->unk_38, 0.02f, 0);
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, 0x2F204080, 1.0f, 1.0f, 1.0f, pvars->unk_48, pvars->unk_38, -0.02f, 0);
                }
                if (deployable_10a9_fast_strips_on != 0) {
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, deployable_10a9_fast_strip_colors[team], 1.0f, 1.0f, 1.0f, pvars->unk_4C, pvars->unk_3C, 0.04f, 0);
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, deployable_10a9_fast_strip_colors[team], 1.0f, 1.0f, 1.0f, pvars->unk_4C, pvars->unk_3C, -0.04f, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_005537B8 */

/* localdecomp:start func_L39_00553C30 */
__asm__(".extern D_L39_0024B158, 4");
__asm__(".extern D_L39_0024B15C, 4");
__asm__(".extern D_L39_0024B160, 4");
__asm__(".extern D_L39_0024B164, 4");
__asm__(".extern D_L39_0024B168, 4");
__asm__(".extern D_L39_0024B16C, 4");
__asm__(".extern D_L39_0024B170, 4");
__asm__(".extern D_L39_0024B174, 4");
__asm__(".extern D_L39_0024B178, 4");
__asm__(".extern D_L39_0024B17C, 4");
__asm__(".extern D_L39_0024B180, 4");
/* Draw callback of the dying deployable: the same layers with alpha falling as its death timer
   runs, and the moby's own alpha fading too. */
void deployable_10a9_draw_dying_mp(struct Moby *moby) {
    u8 state;
    struct Deployable10a92Vars *pvars;
    s32 team;
    f32 distance;
    f32 r;
    f32 near_fade;
    f32 far_fade;

    if (moby != 0) {
        state = moby->state;
        if (state != 0xFE) {
            if (state == 0xFD) {
                return;
            }
            pvars = moby->pvar;
            if (pvars != 0) {
                team = ((Deployable10a9SpawnMpUnk18 *)(*(u8 **)&pvars->unk_18[20]))->unk_2548;
                pvars->roll_44 = angle_add(pvars->roll_44, rand_range_mp(-0.5f, -1.0f) * DEG_TO_RAD(1.0f));
                pvars->texture_turn_34 = angle_add(pvars->texture_turn_34, rand_range_mp(-1.0f, -2.0f) * DEG_TO_RAD(1.0f));
                pvars->roll_48 = angle_add(pvars->roll_48, rand_range_mp(-1.0f, -1.5f) * DEG_TO_RAD(1.0f));
                pvars->push = angle_add(pvars->push, rand_range_mp(-1.5f, -2.5f) * DEG_TO_RAD(1.0f));
                pvars->roll_4C = angle_add(pvars->roll_4C, rand_range_mp(-0.5f, -1.5f) * DEG_TO_RAD(1.0f));
                pvars->texture_turn_3C = angle_add(pvars->texture_turn_3C, rand_range_mp(-0.5f, -1.5f) * DEG_TO_RAD(1.0f));
                distance = dist2_xy(&moby->position, view_camera_mp);
#ifdef VERSION_KR
                near_fade = distance < deployable_10a9_near_fade_end ? (distance - deployable_10a9_near_fade_start) / (deployable_10a9_near_fade_end - deployable_10a9_near_fade_start) : 1.0f;
                near_fade = near_fade > 0.0f ? near_fade : 0.0f;
#else
                r = distance < deployable_10a9_near_fade_end ? (distance - deployable_10a9_near_fade_start) / (deployable_10a9_near_fade_end - deployable_10a9_near_fade_start) : 1.0f;
                near_fade = r < 0.0f ? 0.0f : r;
#endif
#ifdef VERSION_KR
                far_fade = distance < deployable_10a9_far_fade_end ? (distance - deployable_10a9_far_fade_start) / (deployable_10a9_far_fade_end - deployable_10a9_far_fade_start) : 1.0f;
                far_fade = far_fade > 0.0f ? far_fade : 0.0f;
#else
                r = distance < deployable_10a9_far_fade_end ? (distance - deployable_10a9_far_fade_start) / (deployable_10a9_far_fade_end - deployable_10a9_far_fade_start) : 1.0f;
                if (r < 0.0f) {
                    far_fade = 0.0f;
                } else {
                    far_fade = r;
                }
#endif
                if (deployable_10a9_billboard_on) {
                    u32 color = deployable_10a9_billboard_colors[team];
                    fx_billboard(&moby->position, 0x39, ((0x4F - pvars->unk_14 * 2) << 24) | (color & 0xFFFFFF), 1, 0.1875f, 0.0f, pvars->texture_turn_34);
                    fx_billboard(&moby->position, 0x39, ((0x4F - pvars->unk_14 * 2) << 24) | (color & 0xFFFFFF), 1, 0.1875f, 0.0f, -pvars->texture_turn_3C);
                }
                if (deployable_10a9_core_quad_on) {
                    holo_quad(moby, &moby->position, 0xB, ((0x3F - pvars->unk_14 * 2) << 24) | (deployable_10a9_core_quad_colors[team] & 0xFFFFFF), 0.22500001f, 0.01f, pvars->push, 1);
                }
                if (far_fade > 0.25f && deployable_10a9_outer_quad_on) {
                    u32 color = deployable_10a9_outer_quad_colors[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha < 0x80 ? alpha : 0x7F;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_quad(moby, &moby->position, 0xB, ((0x3F - pvars->unk_14 * 2) << 24) | (color & 0xFFFFFF), 1.0f, 0.01f, pvars->push, 1);
                }
                if (far_fade > 0.0f && deployable_10a9_ring_quad_on) {
                    u32 color = deployable_10a9_ring_quad_colors[team];
                    if (far_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * far_fade);
                        alpha = alpha < 0x80 ? alpha : 0x7F;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_quad(moby, &moby->position, 8, ((0x3F - pvars->unk_14 * 2) << 24) | (color & 0xFFFFFF), 1.1f, 0.01f, pvars->push, 1);
                }
                if (deployable_10a9_flat_strip_on) {
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, ((0x3F - pvars->unk_14 * 2) << 24) | (deployable_10a9_flat_strip_colors[team] & 0xFFFFFF), 1.0f, 1.0f, 1.0f, pvars->roll_44, pvars->texture_turn_34, 0.0f, 0);
                }
                if (near_fade > 0.2f && deployable_10a9_slow_strips_on) {
                    u32 color = deployable_10a9_slow_strip_colors[team];
                    if (near_fade != 1.0f) {
                        u8 alpha = (s32)((f32)(s32)(color >> 24) * near_fade);
                        alpha = alpha < 0x80 ? alpha : 0x7F;
                        color = (alpha << 24) | (color & 0xFFFFFF);
                    }
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, ((0x3F - pvars->unk_14 * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, pvars->roll_48, pvars->push, 0.02f, 0);
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, ((0x3F - pvars->unk_14 * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, pvars->roll_48, pvars->push, -0.02f, 0);
                }
                if (deployable_10a9_fast_strips_on) {
                    u32 color = deployable_10a9_fast_strip_colors[team];
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, ((0x3F - pvars->unk_14 * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, pvars->roll_4C, pvars->texture_turn_3C, 0.04f, 0);
                    holo_masked_strip(moby, &moby->position, 0x43, 0x43, ((0x3F - pvars->unk_14 * 2) << 24) | (color & 0xFFFFFF), 1.0f, 1.0f, 1.0f, pvars->roll_4C, pvars->texture_turn_3C, -0.04f, 0);
                }
                moby->opacity = 0x15 - pvars->unk_14;
            }
        }
    }
}
/* localdecomp:end func_L39_00553C30 */
