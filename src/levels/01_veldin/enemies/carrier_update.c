#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/01_veldin/enemies/carrier_update.h"
#include "pvars/veldin.h"
#include "structs/enemy.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"

typedef struct {
    /* 0x00 */ u8 bsphere[0x98];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 ray_coll[0xE];
    /* 0xAA */ s16 oclass;
} R;
typedef struct {
    u8 unk_00[0x18];
    f32 unk_18;
    u8 unk_1C[4];
    u8 unk_20;
    u8 unk_21[0x10];
    u8 unk_31;
    u8 pad_32[0x36];
    void *pvars;
    u8 pad_6C[0x3];
    u8 unk_6F;
    u8 unk_70[0x25];
    u8 unk_95;
    u8 unk_96[0x12];
    u8 unk_A8;
} O;
typedef struct {
    /* 0x000 */ u8 unk_00[0x3E];
    /* 0x03E */ u8 life_state;
    /* 0x03F */ u8 unk_3F[0x20];
    /* 0x05F */ u8 infected;
    /* 0x060 */ u8 unk_60[6];
    /* 0x066 */ s16 unk_66;
    /* 0x068 */ u8 unk_68[0x198 - 0x68];
    /* 0x198 */ s16 flags;
    /* 0x19A */ u8 unk_19A[0x2C0 - 0x19A];
    /* 0x2C0 */ s32 zone;
    /* 0x2C4 */ f32 scale;
    /* 0x2C8 */ s32 zone2;
    /* 0x2CC */ f32 scale2;
    /* 0x2D0 */ u8 unk_2D0[0x10];
    /* 0x2E0 */ s32 moby_index;
    /* 0x2E4 */ s32 moby_group_index;
    /* 0x2E8 */ u8 unk_2E8[0x10];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0x4C];
    /* 0x348 */ s32 path_index;
    /* 0x34C */ u8 unk_34C[8];
    /* 0x354 */ s32 moby_index2;
} P;
typedef struct {
    /* 0x000 */ u8  pad0[0x30];
    /* 0x030 */ f32  health;
    /* 0x034 */ u8  pad34[0x32];
    /* 0x066 */ s16  point_count;
    /* 0x068 */ u8  pad68[0x3C];
    /* 0x0A4 */ f32  stop_distance;
    /* 0x0A8 */ s32  walker_flags;
    /* 0x0AC */ u8  padAC[0x78];
    /* 0x124 */ u8  rate;
    /* 0x125 */ u8  pad125[0xF];
    /* 0x134 */ s32  path;
    /* 0x138 */ u8  pad138[0x28];
    /* 0x160 */ u8  unk_160;
    /* 0x161 */ u8  pad161[0xBF];
    /* 0x220 */ struct TargetInfo target_info;
    /* 0x240 */ u8 unk_240[0x64];
    /* 0x2A4 */ f32  unk_2A4;
    /* 0x2A8 */ f32  unk_2A8;
    /* 0x2AC */ u8  pad2AC[0x18];
    /* 0x2C4 */ f32  unk_2C4;
    /* 0x2C8 */ u8  pad2C8[0x20];
    /* 0x2E8 */ f32  unk_2E8;
    /* 0x2EC */ f32  swing_angle;
    /* 0x2F0 */ s32  trigger_shape;
    /* 0x2F4 */ s16  unk_2F4;
    /* 0x2F6 */ s16  swing_sign;
    /* 0x2F8 */ s32  unk_2F8;
    /* 0x2FC */ f32  unk_2FC;
    /* 0x300 */ vu0_v4  unk_300;
    /* 0x310 */ u8  pad310[0x8];
    /* 0x318 */ f32  unk_318;
    /* 0x31C */ u8  pad31C[0xC];
    /* 0x328 */ f32  unk_328;
    /* 0x32C */ u8  pad32C[0x4];
    /* 0x330 */ s16  timer;
    /* 0x332 */ s16  unk_332;
    /* 0x334 */ s32  sound;
    /* 0x338 */ s32  unk_338;
    /* 0x33C */ f32  vel_x;
    /* 0x340 */ s32  path_index;
    /* 0x344 */ s32  unk_344;
    /* 0x348 */ s32  unk_348;
    /* 0x34C */ s32  unk_34C;
    /* 0x350 */ u8  pad350[0x4];
    /* 0x354 */ s32  unk_354;
    /* 0x358 */ s32  unk_358;
} AP;

typedef struct {
    /* 0x00 */ s32 n;
    /* 0x04 */ s32 unk_04[3];
} Q16;

/* localdecomp:start func_L01_003AF290 */
extern s32 carrier_pre_update(struct Moby *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_change_state(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern void walker_move_by(void *, void *);
extern void angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern f32 dist2_xy(void *, void *);
extern s32 enemy_knockback_update(void *, void *);
extern void carrier_fire_shot(struct Moby *, void *);
extern void carrier_update_visuals(struct Moby *);
extern void carrier_destroy(void *);
extern void moby_points_smoke_and_explode(void *o, s32 n, s32 *arr, f32 sc);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern f32 cosine_ease(f32, f32, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void approach_eased_speed(void *, f32, f32, f32, f32);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern u8 sound_slots_base[];
extern u8 hero_position[];
extern u8 D_001426E1[];
extern s32 level_current_veldin;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001DE520_sda;
__asm__(".extern D_001DE520_sda, 4");
extern struct Hero hero;
extern Q16 *map_path_table_3AF290[];

/* Update for an armed carrier moby (probably a Tyhrranoid vehicle) with a pilot and riders:
   sub-state picks when to move along its paths or attack, and the state handles rising, driving,
   turning to the target, swinging a sustained shot, firing bursts and dying. */
void carrier_update(struct Moby *moby) {
    AP *pvars = moby->pvar;
    vu0_v4 a, b, c, d, e;
    Q16 *path, *q11, *q12;
    u8 *end_point, *sound_slot;
    s32 swing_sign, engine_sound, t, beam_start_sound, beam_stop_sound, burst_start_sound, burst_stop_sound, death_sound, r, trigger_shape;
    u8 bb;
    f32 f20, f21, f, fa, swing_angle;

    if (carrier_pre_update((O *)moby) != 0) return;
    engine_sound = pvars->sound;
    if (engine_sound == -1 || ((struct SoundSlot *)(sound_slot = sound_slots_base + (engine_sound << 7)))->owner != moby || sound_slot[0xD0] == 0)
        pvars->sound = moby_play_sound(1, 4, moby);
    switch (moby->behavior) {
    case 0:
        if (moby->state == 0xD) break;
        if (moby_substate_entered(moby) != 0 || moby->state == 3) {
            if (moby->state != 0xB) moby_set_state(moby, 2, -1);
        }
        trigger_shape = pvars->trigger_shape;
        if (trigger_shape != -1 && pvars->unk_2F4 == 0) {
            if (moby->state == 9) break;
            if (point_in_shape_group(hero_position, trigger_shape) == 0) break;
            if (level_current_veldin == 1 && D_001426E1[0] == 0) break;
            pvars->walker_flags &= ~0x400;
            moby_set_state(moby, 9, -1);
            break;
        }
        if (pvars->target_info.valid != 1 && pvars->unk_358 == 0) break;
        pvars->walker_flags &= ~0x400;
        if (pvars->unk_348 != -1) moby_set_state(moby, 1, 2);
        else moby_set_state(moby, 1, 1);
        break;
    case 1:
        if (moby->state == 0xD) break;
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            moby_set_state(moby, 4, -1);
            if (pvars->path_index != -1 && pvars->unk_2F4 == 0) moby_set_state(moby, 0xC, -1);
        }
        if (pvars->unk_358 != 0 && pvars->target_info.valid != 1)
            enemy_find_target(moby, -1, 0, 0, 0, 0, 1, 0, 0, 0, 100.0f, 10.0f, 1.0f);
        if (pvars->target_info.valid == 1) {
            if (moby->state == 0xC) break;
            if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 10.0f) {
                moby_change_state(moby, 7, -1);
                break;
            }
            if (moby->state == 5) {
                moby_set_state(moby, 6, -1);
                break;
            }
            if (moby->state == 8) moby_set_state(moby, 1, 0);
            break;
        }
        if (moby->state == 4 || moby->state == 5 || moby->state == 8) moby_set_state(moby, 1, 0);
        break;
    case 2:
        if (moby->state == 0xD) break;
        if (moby_substate_entered(moby) != 0 || moby->state == 1) moby_change_state(moby, 6, -1);
        if (pvars->unk_348 != -1 && pvars->unk_354 == -1) {
            a.x = fast_cos(fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            a.y = fast_sin(fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            f20 = moby->matrix[1].x * a.x + moby->matrix[1].y * a.y;
            a.z = 0.0f;
            if (pvars->unk_34C != 0) f20 = -f20;
            f21 = a.z;
            path = map_path_table_3AF290[pvars->unk_348];
            end_point = (u8 *)(path + 1);
            if (!(f21 < f20)) end_point += (path->n - 1) * 16;
            b = *(vu0_v4 *)end_point;
            vec_sub_ba(&b, &b, &moby->position);
            if (pvars->stop_distance < vec_length(&b)) {
                fa = f20 / vec_length(&a);
                if (!(f21 < f20)) fa = -fa;
                approach_eased_speed(&pvars->vel_x, fa, 0.040000003f, 0.040000003f, 0.6f);
                vec_set_length(&b, &b, pvars->vel_x);
                c = moby->position;
                walker_move_by(moby, &b);
                vec_sub_ba(&c, &moby->position, &c);
                vec_add_ab(&pvars->unk_300, &pvars->unk_300, &c);
            }
            angle_approach(&moby->rotation.z, &pvars->rate, pvars->unk_328, 0.040000003f, 0.040000003f, 2.0000002f, 0);
            if (angle_between(moby->rotation.z, pvars->unk_328) < 0.034906585f) {
                if (vec3_dot(&moby->matrix[0], &a) < 0.0f)
                    damage_queue_add_unpushed(moby, 0, 0x10000, &moby->position, 500.0f);
            }
        }
        if (pvars->unk_358 != 0 && pvars->target_info.valid != 1)
            enemy_find_target(moby, -1, 0, 0, 0, 0, 1, 0, 0, 0, 100.0f, 10.0f, 1.0f);
        if (pvars->target_info.valid == 1) {
            if (moby->state != 0xC) {
                if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 10.0f) {
                    moby_change_state(moby, 7, -1);
                    break;
                }
                if (moby->state == 5) {
                    moby_set_state(moby, 6, -1);
                    break;
                }
                if (moby->state != 8) break;
                moby_set_state(moby, 1, 0);
                break;
            }
        }
        if (moby->state == 4 || moby->state == 5 || moby->state == 8) moby_set_state(moby, 1, 0);
        break;
    }
    switch (moby->state) {
    case 2:
        if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 8);
        if (!(moby->anim_flags & 2)) break;
        moby_set_state(moby, 3, -1);
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            pvars->walker_flags |= 0x400;
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 8);
        }
        if (walker_follow_path_by_index(moby, pvars->unk_344) == 0) break;
        q11 = map_path_table_3AF290[pvars->unk_344];
        f20 = vec_distance_xy(&moby->position, q11 + 1);
        if (vec_distance_xy(&moby->position, q11 + q11->n) < f20) walker_set_path(moby, q11, 0, q11->n - 1);
        else walker_set_path(moby, q11, q11->n - 1, 0);
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 8);
            walker_set_params(moby, 0.0024f, 0.080000006f, 0.0012566372f, 0.03490659f);
        }
        walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        if (angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.017453292f)
            moby_set_state(moby, 5, -1);
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            pvars->walker_flags |= 0x400;
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 8);
            if (pvars->path == 0) {
                q12 = map_path_table_3AF290[pvars->path_index];
                f20 = vec_distance_xy(&moby->position, q12 + 1);
                if (vec_distance_xy(&moby->position, q12 + q12->n) < f20) walker_set_path(moby, q12, 0, 0);
                else walker_set_path(moby, q12, q12->n - 1, 0);
            }
        }
        if (walker_follow_path_by_index(moby, pvars->path_index) != 0) {
            pvars->unk_2F4 = 1;
            moby_set_state(moby, 1, -1);
        }
        break;
    /* Sweeping attack: the aim point eases out and back while the shot fires every few frames. */
    case 6:
        r = moby_state_entered(moby);
        if (r != 0) {
            if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 8);
            pvars->timer = 10;
            pvars->unk_332 = 20;
            pvars->unk_300 = pvars->target_info.position;
            pvars->unk_2E8 = -2.0f;
            pvars->swing_angle = -0.2617994f;
            pvars->unk_2F8 = 330;
            pvars->unk_2FC = 0.003030303f;
            pvars->swing_sign = 1;
            beam_start_sound = pvars->unk_338;
            if (beam_start_sound == -1 || ((struct SoundSlot *)(sound_slot = sound_slots_base + (beam_start_sound << 7)))->owner != moby || sound_slot[0xD0] == 0)
                pvars->unk_338 = moby_play_sound(0, 4, moby);
        }
        d = (vu0_v4){0.0f, 0.0f, 1.0f, 0.0f};
        f21 = (f32)pvars->unk_2F8 * pvars->unk_2FC;
        moby_point_position(moby, 0, &a);
        if (pvars->unk_358 == 0) {
            vec_sub_ab(&b, &pvars->unk_300, &a);
        } else {
            f = fast_atan2(moby->matrix[0].x, moby->matrix[0].y);
            b.x = fast_cos(f) * pvars->unk_2C4;
            f = fast_atan2(moby->matrix[0].x, moby->matrix[0].y);
            b.y = fast_sin(f) * pvars->unk_2C4;
            b.z = 0.0f;
            vec_add_ba(&pvars->unk_300, &b, &moby->position);
        }
        if (pvars->unk_2C4 < vec_length(&b)) {
            vec_set_length(&b, &b, pvars->unk_2C4);
            vec_add_ba(&b, &b, &moby->position);
            b.z = pvars->unk_300.z;
            b.z = raycast_down_height_front(&b, 0, 0, 0.5f);
            vec_sub_ba(&b, &b, &moby->position);
        }
        f = vec_length(&b);
        vec_set_length(&b, &b, f + pvars->unk_2E8);
        vec_add_ba(&c, &moby->position, &b);
        c.z = pvars->unk_300.z;
        c.z = raycast_down_height_front(&c, 0, 0, 0.5f);
        vec_sub_ab(&c, &c, &moby->position);
        vec_rotate_axis(&c, &c, &d, pvars->swing_angle);
        e = c;
        vec_add_ba(&e, &e, &moby->position);
        vec_set_length(&c, &c, 0.70000005f);
        f = fast_atan2(vec_distance_xy(&e, &a), a.z - e.z);
        f20 = angle_sub(f, moby->rotation.y);
        f = angle_sub(fast_atan2(e.x - a.x, e.y - a.y), moby->rotation.z);
        if (1.5707964f < f20) f20 = 1.5707964f;
        else if (f20 < 0.0f) f20 = 0.0f;
        if (1.5707964f < f) f = 1.5707964f;
        else if (f < -1.5707964f) f = -1.5707964f;
        pvars->unk_2A4 = f20;
        pvars->unk_2A8 = f;
        if (timer_tick(&pvars->unk_2F8) != 0) {
            beam_stop_sound = pvars->unk_338;
            if (beam_stop_sound != -1 && ((struct SoundSlot *)(sound_slot = sound_slots_base + (beam_stop_sound << 7)))->owner == moby && sound_slot[0xD0] != 0)
                sound_stop(beam_stop_sound);
            pvars->unk_338 = -1;
            moby_set_state(moby, 8, -1);
        } else {
            f = cosine_ease(8.0f, -2.0f, f21);
            swing_sign = pvars->swing_sign;
            swing_angle = pvars->swing_angle + (f32)swing_sign * 0.005f;
            pvars->unk_2E8 = f;
            pvars->swing_angle = swing_angle;
            if (0.2617994f < fabs_asm(swing_angle)) pvars->swing_sign = -swing_sign;
        }
        if (timer_tick_short(&pvars->unk_332) == 0) break;
        carrier_fire_shot(moby, 0);
        pvars->unk_332 = 5;
        break;
    /* Burst attack at the target: ten shots, then state 8. */
    case 7:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 8);
            pvars->timer = 10;
            pvars->unk_332 = 5;
            burst_start_sound = pvars->unk_338;
            if (burst_start_sound == -1 || ((struct SoundSlot *)(sound_slot = sound_slots_base + (burst_start_sound << 7)))->owner != moby || sound_slot[0xD0] == 0)
                pvars->unk_338 = moby_play_sound(0, 4, moby);
        }
        if (dist2_xy(&moby->position, &pvars->target_info.position) < 81.0f) {
            walker_set_params(moby, 0.0024f, 0.080000006f, 0.02792527f, 1.3962635f);
            if (pvars->target_info.target == (s32)hero.body_moby) {
                vec_scale(&a, &hero.vel, 10.0f);
                vec_add_ab(&pvars->target_info.position, &hero.pos, &a);
            }
        } else {
            walker_set_params(moby, 0.0024f, 0.080000006f, 0.0069813174f, 0.34906587f);
        }
        if (pvars->unk_348 == -1)
            walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        moby_point_position(moby, 0, &a);
        f20 = angle_sub(fast_atan2(vec_distance_xy(&pvars->target_info.position, &a), a.z - pvars->target_info.position.z), moby->rotation.y);
        f = angle_sub(fast_atan2(pvars->target_info.position.x - a.x, pvars->target_info.position.y - a.y), moby->rotation.z);
        pvars->unk_2A4 = f20;
        pvars->unk_2A8 = f;
        if (timer_tick_short(&pvars->unk_332) == 0) break;
        carrier_fire_shot(moby, (void *)1);
        pvars->unk_332 = 5;
        if (pvars->timer-- > 0) break;
        burst_stop_sound = pvars->unk_338;
        if (burst_stop_sound != -1 && ((struct SoundSlot *)(sound_slot = sound_slots_base + (burst_stop_sound << 7)))->owner == moby && sound_slot[0xD0] != 0)
            sound_stop(burst_stop_sound);
        pvars->unk_338 = -1;
        moby_set_state(moby, 8, -1);
        break;
    /* Rise by 5 units over 60 frames, then restore collision. */
    case 9:
        if (moby_state_entered(moby) != 0) pvars->unk_332 = 60;
        if (timer_tick_short(&pvars->unk_332) != 0) {
            moby->collision = moby->pclass->collision;
            pvars->unk_2F4 = 1;
            moby_set_state(moby, 10, -1);
        } else {
            moby->position.z = cosine_ease(pvars->unk_318 + 5.0f, pvars->unk_318, (f32)pvars->unk_332 / 60.0f);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) moby_play_sound(3, 0, moby);
        r = enemy_knockback_update(moby, &pvars->unk_160);
        death_sound = pvars->unk_338;
        if (death_sound != -1) {
            if (((struct SoundSlot *)(sound_slot = sound_slots_base + (death_sound << 7)))->owner == moby && sound_slot[0xD0] != 0)
                sound_stop(death_sound);
            pvars->unk_338 = -1;
        }
        if ((r & 1) || pvars->health <= 0.0f) {
            carrier_destroy(moby);
            return;
        }
        if (r & 2) moby_set_state(moby, 1, moby->behavior);
        break;
    }
    if (moby->behavior != 0) moby_points_smoke_and_explode(moby, pvars->point_count, &D_001DE520_sda, 1.0f);
    carrier_update_visuals((struct Moby *)moby);
}
/* localdecomp:end func_L01_003AF290 */


/* localdecomp:start func_L01_003B0498 */
extern s32 game_mode_current_0498;
__asm__(".extern D_L01_001D6694_0498, 16");
extern s16 D_L01_001A4DBC_0498[];
extern u8 camera_transform[];
extern u8 *moby_array_0498;
__asm__(".extern D_L01_001E001C_0498, 16");
extern struct MapPathTable *map_path_table[];
extern s16 *moby_groups[];
extern u32 popup_seen_bits[];
extern u8 *moby_array;
__asm__(".extern D_001E001C_sda, 4");
extern s32 moby_group_total;
__asm__(".extern D_001E0058_sda, 4");
extern s32 carrier_init(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 (**class_vtable_get(s32, s32, s32))(void *);
extern s32 game_mode_in_cutscene(void);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void enemy_roster_add(void *, s32);

/* Per-frame upkeep of the carrier: initializes it, holds it until the linked interface's flag is
   set, takes hits, follows its path's height, keeps the attached riders in place, joins the
   enemy roster and searches for a target. Returns 1 only if initialisation asks the update to
   stop. */
s32 carrier_pre_update(struct Moby *moby) {
    P *pvars = moby->pvar;
    s32 active;
    if (moby->state == 0 && carrier_init(moby) != 0) return 1;
    if (game_mode_current_0498 == 2) D_L01_001A4DBC_0498[0] = 0x3C;
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform, &((struct Moby *)moby)->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    active = 1;
    if (pvars->moby_index2 != -1) {
        s32 (**iface)(void *) = class_vtable_get(0xF6E, 0, 4);
        if (iface != 0) {
            u32 flag_bit = (*iface)(moby_array + (pvars->moby_index2 << 8));
            if ((popup_seen_bits[flag_bit >> 2] & (1 << (flag_bit & 0x1F))) == 0) {
                active = 0;
            } else if (game_mode_in_cutscene() != 0) {
                active = 0;
            } else {
                pvars->moby_index2 = -1;
                pvars->unk_2F8 = 0;
            }
        } else {
            active = 0;
        }
    }
    if (active) {
        if (enemy_take_hit(moby, (u8 *)pvars + 0x160, 0, 0, 0) != 0) {
            if (pvars->unk_66 < 5) pvars->unk_66 = pvars->unk_66 + 1;
        }
        if (pvars->life_state == 2) carrier_destroy(moby);
    } else {
        moby->hit = 0xFF;
        pvars->flags = 0;
    }
    {
        s32 path_index = pvars->path_index;
        if (path_index != -1) moby->position.z = map_path_table[path_index]->pts[0].z;
    }
    if (pvars->moby_index != -1) {
        R *rider = (R *)(moby_array + (pvars->moby_index << 8));
        moby_attach_to_joint(moby, rider, 1, 0);
        rider->collision = 0;
    }
    if (pvars->moby_group_index != -1) {
        s32 rider_count = 0;
        s16 *member = moby_groups[pvars->moby_group_index];
        while ((pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[pvars->moby_group_index])) {
            R *rider = (R *)(moby_array_0498 + ((*(u16 *)member & 0x7FFF) << 8));
            if (rider == 0) break;
            if (rider->oclass == 0x16BD || rider->oclass == 0x16E4) {
                moby_attach_to_joint(moby, rider, rider_count + 2, 0);
                rider_count++;
                rider->collision = 0;
            }
            member++;
        }
    }
    if (pvars->infected != 0) enemy_roster_add(moby, 5);
    else enemy_roster_add(moby, 3);
    if (pvars->infected != 0) {
        if (moby->behavior == 0) enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
        else enemy_find_target(moby, pvars->zone2, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale2, 10.0f, 1.0f);
    } else {
        if (moby->behavior == 0) enemy_find_target(moby, pvars->zone, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale, 10.0f, 1.0f);
        else enemy_find_target(moby, pvars->zone2, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale2, 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L01_003B0498 */

/* localdecomp:start func_L01_003B08A0 */
extern f32 rand_angle(void);
extern void vec3_cross(void *, void *, void *);
/* Initializes the carrier: walker, hit reaction and health settings; if it has a path it starts
   halfway between the path's first and last points, turned across it, and one with a trigger
   shape starts 5 units lower. Returns 0. */
s32 carrier_init(void *arg) {
    struct Moby *moby = arg;
    CarrierInitVars *pvars = (CarrierInitVars *)moby->pvar;
    pvars->angle = rand_angle();
    moby->update_dist = 0x32;
    moby->bangles = 0x1F;
    pvars->behavior = 0xFF;
    pvars->unk_17C = 0;
    pvars->unk_180 = 0;
    pvars->probe_range = 0.5f;
    pvars->no_flinch = 1;
    pvars->probe_offset = 0.5f;
    pvars->light_hit_sequence = 2;
    pvars->heavy_hit_sequence = 2;
    pvars->light_hit_key = 2;
    pvars->death_key = 0;
    pvars->walker.step_down = 1.0f;
    pvars->walker.stop_distance = 1.0f;
    pvars->state = 0xD;
    pvars->repel = 0.15f;
    pvars->heavy_hit_key = 2;
    pvars->finish_frame = 0xFF;
    pvars->walker.radius = 0.9f;
    pvars->walker.clearance = 0.05f;
    pvars->walker.step_up = 0.5f;
    pvars->walker.max_slope = 0.7853982f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.flags |= 4;
    pvars->walker.gravity = 0.00392f;
    walker_set_params(moby, 0.0024f, 0.16000001f, 0.010053097f, 0.25132743f);
    pvars->look_distance = 0x14;
    pvars->look_height = 0xE;
    if (pvars->max_health == 0) {
        pvars->max_health = 4;
        pvars->health = 4.0f;
    }
    if (pvars->damage == 0) pvars->damage = 1;
    pvars->aim_height = 0.75f;
    pvars->hit_sound = 1;
    pvars->life_state = 3;
    pvars->suckable = 0;
    pvars->riftable = 0;
    pvars->unk_66 = 0;
    if (pvars->unk_2F0 != -1) {
        pvars->unk_2F4 = 0;
        moby->collision = 0;
        moby->position.z -= 5.0f;
    }
    if (pvars->map_path_index != -1) {
        vu0_v4 *path = (vu0_v4 *)map_path_table[pvars->map_path_index];
        vu0_v4 up;
        vu0_v4 along;
        vu0_v4 across;
        moby->position = path[1];
        *(vu0_q *)&up = 0;
        up.z = 1.0f;
        if (pvars->unk_34C == 0) vec_sub_ba(&along, &path[*(s32 *)path], &path[1]);
        else vec_sub_ab(&along, &path[1], &path[*(s32 *)path]);
        vec3_cross(&across, &along, &up);
        moby->rotation.z = fast_atan2(across.x, across.y);
        pvars->rot = moby->rotation;
        vec_sub_ab(&along, &path[1], &path[*(s32 *)path]);
        vec_set_length(&along, &along, vec_length(&along) * 0.5f);
        vec_add_ba(&along, &path[*(s32 *)path], &along);
        moby->position = along;
    }
    pvars->pos = moby->position;
    moby_set_state(moby, 1, 0);
    if (pvars->unk_344 != -1) moby_set_state(moby, 0xB, -1);
    if (pvars->unk_350 == 0) moby->ray_coll |= 0x80;
    return 0;
}
/* localdecomp:end func_L01_003B08A0 */

/* localdecomp:start func_L01_003B0BD8 */
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void moby_killed(void *, s32, s32);
extern u8 zero_vector[8];

/* Breaks the carrier into pieces and reports it as killed. */
void carrier_break_apart(struct Moby *moby) {
    moby_break_apart(moby, 0x1FFF, zero_vector, 1, 25, 0.8f, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0);
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L01_003B0BD8 */

/* localdecomp:start func_L01_003B0C60 */
extern f32 carrier_wobble_phase_speed, carrier_wobble_turn_speed, carrier_wobble_amplitude;
__asm__(".extern D_L01_001DE53C, 4");
__asm__(".extern D_L01_001DE540, 4");
__asm__(".extern D_L01_001DE544, 4");
extern s32 game_mode_current_0C60;
__asm__(".extern D_L01_001D6694_0C60, 16");
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void draw_callback2_add(void *, void *);
extern void carrier_glows_draw(void *);
/* Per-frame visuals of the carrier: drives its joint layer, counts frames, wobbles it and, while
   visible and active, queues its glow draw callback. */
void carrier_update_visuals(struct Moby *moby) {
    u8 *pvars = moby->pvar;
    joint_layer_drive(moby, pvars + 0x240, 0, 0.0432f, 0.43200004f);
    if (moby->state_time <= 0xFFFE) moby->state_time = moby->state_time + 1;
    moby_wobble(moby, pvars + 0x2D8, pvars + 0x2DC, carrier_wobble_amplitude * 0.017453292f, carrier_wobble_phase_speed * 0.017453292f * 0.020000001f, carrier_wobble_turn_speed * 0.017453292f * 0.020000001f);
    if (game_mode_current_0C60 == 0) {
        if (moby->in_view != 0) {
            if (moby->behavior != 0) draw_callback2_add(carrier_glows_draw, moby);
        }
    }
}
/* localdecomp:end func_L01_003B0C60 */

/* localdecomp:start func_L01_003B0D48 */
typedef struct {
    /* 0x00 */ u8 bsphere[0x68];
    /* 0x68 */ u8 *pvar;
    /* 0x6C */ u8 loop_sound[0x3E];
    /* 0xAA */ s16 oclass;
} CarrierGroupMember;
extern u8 *moby_array_0D48;
__asm__(".extern D_L01_001E001C_0D48, 16");

typedef struct {
    /* 0x000 */ u8 pad_00[0xD24];
    /* 0xD24 */ s32 unk_D24;
} CarrierGroupMemberUnk68;

__asm__(".extern D_001E0058_sda, 4");
/* Sets the word at pvars +0xD24 to 1 on every class 0x194C moby in the moby's group. */
void carrier_flag_group_mobys(struct Moby *moby) {
    if (moby->group != 0xFF) {
        s16 *member = moby_groups[moby->group];
        while (moby->group != 0xFF && moby->group <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[moby->group])) {
            CarrierGroupMember *other = (CarrierGroupMember *)(moby_array_0D48 + ((*(u16 *)member & 0x7FFF) << 8));
            if (other == 0) break;
            if (other->oclass == 0x194C) ((CarrierGroupMemberUnk68 *)other->pvar)->unk_D24 = 1;
            member++;
        }
    }
}
/* localdecomp:end func_L01_003B0D48 */

/* localdecomp:start func_L01_003B0E00 */
extern vu0_v4 camera_position;
extern void func_0043A778(void *, s32, void *);
extern void func_0040E620(void *dst, void *src, f32 s);
extern void func_003CCC20(void *, void *, void *, void *, f32);

/* Probably fires a shot from the carrier's gun: it starts at joint 11, nudged toward the camera,
   and heads along the line from joint 12 to joint 11 at 0.7 a frame. The second argument is
   passed through to the spawner. */
void carrier_fire_shot(struct Moby *moby, void *a1) {
    vu0_v4 rear_joint;
    vu0_v4 front_joint;
    vu0_v4 muzzle_pos;
    vu0_v4 velocity;
    struct CarrierFireShotVars *pvars = moby->pvar;
    func_0043A778(moby, 12, &rear_joint);
    func_0043A778(moby, 11, &front_joint);
    vec_sub_ba(&muzzle_pos, &camera_position, &front_joint);
    func_0040E620(&muzzle_pos, &muzzle_pos, 0.5f);
    vec_add_ba(&muzzle_pos, &muzzle_pos, &front_joint);
    vec_sub_ab(&velocity, &front_joint, &rear_joint);
    func_0040E620(&velocity, &velocity, 0.70000005f);
    func_003CCC20(moby, &muzzle_pos, &velocity, a1, pvars->unk_354 == -1 ? (f32)pvars->damage.damage : 0.0f);
}
/* localdecomp:end func_L01_003B0E00 */
